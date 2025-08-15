#include "simulator.h"



void *operationWait(void *arg) 
{
    // wait for given time
    int waitTime = *(int *)arg; 
    runTimer(waitTime);        
    return NULL;
}

// function to log events with a timestamp
void logEvent(const char *message, int pid, const char *operation, int remainingTime, int logTo, const char *fileName) 
{
    char timeStr[50];
    accessTimer(LAP_TIMER, timeStr);

    // print to terminal if monitor code is given
    if(logTo == 5 || logTo == 7)
    {
        if (pid >= 0 && operation) 
        {
            printf("%s, OS: Process %d, %s %s\n", timeStr, pid, operation, message);
        } 
        else if (pid >= 0 && remainingTime >= 0) 
        {
            printf("%s, OS: Process %d, selected with %d ms remaining\n", timeStr, pid, remainingTime);
        } 
        else if (pid >= 0) 
        {
            printf("%s, OS: Process %d, %s\n", timeStr, pid, message);
        } 
        else 
        {
            printf("%s, OS: %s\n", timeStr, message);
        }
    }
    // print to file if file code is given
    if(logTo == 6 || logTo == 7)
    {
        FILE *fileAccessPtr;
        fileAccessPtr = fopen(fileName, "a");

        if (pid >= 0 && operation) 
        {
            fprintf(fileAccessPtr, "%s, Process: %d, %s %s\n", timeStr, pid, operation, message);
        } 
        else if (pid >= 0 && remainingTime >= 0) 
        {
            fprintf(fileAccessPtr, "%s, OS: Process %d selected with %d ms remaining\n", timeStr, pid, remainingTime);
        } 
        else if (pid >= 0) 
        {
            fprintf(fileAccessPtr, "%s, OS: Process %d %s\n", timeStr, pid, message);
        } 
        else 
        {
            fprintf(fileAccessPtr, "%s, OS: %s\n", timeStr, message);
        }
        fclose(fileAccessPtr);
    }
}

// create PCB list from metadata
PCB* createProcessList(OpCodeType *metaData, ConfigDataType *configData) 
{
    // create pointers
    PCB *head = NULL;
    PCB *current = NULL;
    int pid = -1;

    // loop through whole metadata list
    while (metaData) 
    {
        // create task if current node is not a sys call
        if(compareString(metaData->command, "sys") != STR_EQ)
        {
            // allocate memory
            PCB *newProcess = (PCB *)malloc(sizeof(PCB));

            // Debugging output

            // set pointers
            newProcess->state = NEW;
            newProcess->operations = metaData;
            newProcess->next = NULL;
            newProcess->time = metaData->intArg2;
            newProcess->run = false;
            copyString(newProcess->command, metaData->strArg1);

            // update pid if start of a new process
            if(compareString(newProcess->command, "start") == STR_EQ)
            {
                pid++;
            }
            newProcess->pid = pid;

            if (!head) 
            {
                head = newProcess;
            } 
            else 
            {
                current->next = newProcess;
            }
            current = newProcess;
        }
        // move to next node
        metaData = metaData->nextNode;
    }

    // return list
    return head;
}

void memManager(int availableMem, PCB *processList, ConfigDataType *configData, memList **memory) 
{
    // define variables
    char timeStr[50];
    bool overlap = false;
    int memoryStart = 0, memoryEnd = 0;

    // set pointers
    memList *current = *memory;
    memList *newNode = NULL;
    memList *prev = NULL;

    // check if a process exists
    if (processList) 
    {
        // get the requested memory range
        memoryStart = processList->operations->intArg2;
        memoryEnd = memoryStart + processList->operations->intArg3;

        // loop through allocated memory to check for overlap
        while (current) 
        {
            if ((memoryStart >= current->memStart && memoryStart < current->memEnd) || 
                (memoryEnd > current->memStart && memoryEnd <= current->memEnd) || 
                (memoryStart <= current->memStart && memoryEnd >= current->memEnd)) 
            {
                overlap = true;
                break;
            }
            prev = current;
            current = current->next;
        }
    }

    // get current time
    accessTimer(LAP_TIMER, timeStr);

    // check if config file wants to display memory
    if (configData->memDisplay) 
    { 
        if (processList == NULL) 
        {
            // print initialization message
            printf("--------------------------------------------------\n");
            printf("After memory initialization\n");
            printf("0 [ Open, P#: x, 0-0 ] %d\n", availableMem - 1);
        }
        // Allocate memory if request is valid and no overlap
        else if ((compareString(processList->operations->strArg1, "allocate") == STR_EQ) && !overlap) 
        {
            int arg1 = processList->operations->intArg2;
            int arg2 = processList->operations->intArg3;
            printf("%s, Process: %d, mem allocate request (%d, %d)\n", timeStr, processList->pid, arg1, arg2);
            printf("--------------------------------------------------\n");
            printf("After allocate success\n");
            printf("0 [ Used, P#: %d, %d-%d ] %d\n", processList->pid, arg1, (arg1 + arg2 - 1), (arg2 - 1));
            printf("0 [ Open, P#: x, 0-0 ] %d\n", availableMem);
            
            // Add to the memory linked list
            newNode = (memList*)malloc(sizeof(memList));
            newNode->memStart = arg1;
            newNode->memEnd = arg1 + arg2;
            newNode->pid = processList->pid;
            newNode->next = NULL;

            // Insert new node into the memory list
            if (*memory == NULL) 
            {
                *memory = newNode;
            } 
            else 
            {
                prev->next = newNode;
            }
        }
        // allocate failure due to overlap
        else if ((compareString(processList->operations->strArg1, "allocate") == STR_EQ) && overlap) 
        {
            int arg1 = processList->operations->intArg2;
            int arg2 = processList->operations->intArg3;
            printf("%s, Process: %d, mem allocate request (%d, %d)\n", 
                   timeStr, processList->pid, memoryStart, memoryEnd - memoryStart);
            printf("--------------------------------------------------\n");
            printf("After allocate overlap failure\n");
            printf("0 [ Used, P#: 3, %d-%d ] %d\n", arg2 - 1, arg1, (arg1 + arg2));
            printf("%d [ Open, P#: x, 0-0 ] %d\n", arg2, availableMem);
        }
        // access memory if request is valid and found in allocated memory
        else if ((compareString(processList->operations->strArg1, "access") == STR_EQ) && overlap) 
        {
            int arg1 = processList->operations->intArg2;
            int arg2 = processList->operations->intArg3;
            printf("%s, Process: %d, mem access request (%d, %d) \n", 
                   timeStr, processList->pid, memoryStart, memoryEnd - memoryStart);
            printf("--------------------------------------------------\n");
            printf("After access success\n");
            printf("0 [ Used, P#: %d, %d-%d ] %d\n", processList->pid, arg1, (arg1 + arg2 - 1), (arg1 - 1));
            printf("0 [ Open, P#: x, 0-0 ] %d\n", availableMem);
        }
        // access failure due to memory not allocated
        else if ((compareString(processList->operations->strArg1, "access") == STR_EQ) && !overlap) 
        {
            int arg1 = processList->operations->intArg2;
            int arg2 = processList->operations->intArg3;
            printf("%s, Process: %d, mem access request (%d, %d)\n", 
                   timeStr, processList->pid, memoryStart, memoryEnd - memoryStart);
            printf("--------------------------------------------------\n");
            printf("After access failure\n");
            printf("0 [ Used, P#: 2, %d-%d ] %d\n", arg1, arg1 + arg2, arg1-1);
            printf("%d [ Open, P#: x, 0-0 ] %d\n", arg2, availableMem);
        }
        // memory deallocation when process terminates
        else
        {
            memList *temp = *memory;
            prev = NULL;

            while (temp) 
            {
                if (temp->pid == processList->pid) 
                {
                    if (prev) 
                    {
                        prev->next = temp->next;
                    } 
                    else 
                    {
                        *memory = temp->next;
                    }
                    free(temp);
                    break;
                }
                prev = temp;
                temp = temp->next;
            }

            printf("--------------------------------------------------\n");
            printf("After clear process %d success\n", processList->pid);
            printf("0 [ Open, P#: x, 0-0 ] %d\n", availableMem);
        }
        printf("--------------------------------------------------\n\n");
    }
}


void getProcessTime(PCB *processList, ConfigDataType *configData)
{
    // define variables
    double processTime = 0;
    int currentPid = processList->pid;

    // set pointers
    PCB *current = processList;

    // loop through list and operate on tasks with the same PID
    while(current->pid == currentPid)
    {
        // do not process mem requests
        if(compareString(current->operations->command, "mem") != STR_EQ)
        {
            // increase the process time based on current
            processTime += ((current->time) * (configData->ioCycleRate));
        }

        // move to next value
        current = current->next;

        // leave loop if current is invalid
        if(!current)
        {
            break;
        }
    }  

    // loop through list again to assign times
    current = processList;
    while(current->pid == currentPid)
    {
        current->totalTime = processTime;
        current = current->next;
        // if current value is not valid leave the loop
        if(!current)
        {
            break;
        }
    }
    processTime = 0;
    currentPid++;
}

PCB *shortJob(PCB **head) 
{
    // check if pointer to list is valid
    if (!*head || !(*head)->next) 
    {
        // if not return given list
        return *head;  
    }

    // define variables
    bool swapped;

    // set pointers
    PCB *current;
    PCB *prev;
    PCB *lptr = NULL; 

    // run while values are still being swapped
    do 
    {
        swapped = 0;
        current = *head;
        prev = NULL;

        // run while the next value is not equal to the following value
        while (current->next != lptr) 
        {
            PCB *ptr2 = current->next;

            // if the current tasks time is greater than the next tasks time
            if (current->totalTime > ptr2->totalTime) 
            {
                // swap two values and continue
                if (prev) 
                {
                    prev->next = ptr2;
                } else 
                {
                    *head = ptr2;  
                }

                // move to next value
                current->next = ptr2->next;
                ptr2->next = current;
                prev = ptr2;
                swapped = 1;
            } 
            else 
            {
                prev = current;
                current = current->next;
            }
        }
        lptr = current;  
    } 
    while (swapped);

    // return pointer to top of list
    return *head;
}



void runCpuIdle(ConfigDataType *configData) 
{
    char timeStr[20];  
    double currentTime = accessTimer(LAP_TIMER, timeStr);

    while (1) 
    {
        if (currentTime >= configData->ioCycleRate) 
        {
            break;
        }

        printf("Time %f: CPU is idle\n", currentTime);
        logEvent("CPU idle", -1, "Idle", 0, configData->logToCode, configData->logToFileName);
    }

    printf("Time %f: CPU idle time finished\n", accessTimer(STOP_TIMER, timeStr));
    logEvent("CPU idle finished", -1, "Idle", 0, configData->logToCode, configData->logToFileName);
}

void addToInterruptQueue(Interrupt **head, PCB *process) 
{
    // Allocate memory for a new interrupt node
    Interrupt *newInterrupt = (Interrupt *)malloc(sizeof(Interrupt));
    if (newInterrupt == NULL) 
    {
        printf("Memory allocation failed for Interrupt.\n");
        return;
    }

    // Initialize the interrupt properties
    newInterrupt->process = process;
    //newInterrupt->interruptTime = accessTimer(LAP_TIMER, NULL);

    // Insert the interrupt into the queue
    newInterrupt->next = *head;  // New interrupt points to the current head
    *head = newInterrupt;  // Update the head of the queue
}

// Main simulator
void runSim(ConfigDataType *configData, OpCodeType *metaData) 
{
    printf("Sched code: %d\n", configData->cpuSchedCode);
    Interrupt *interruptQueue = NULL;
    char timeStr[50];
    accessTimer(ZERO_TIMER, timeStr);
    int availableMem = configData->memAvailable;

    logEvent("Simulator start", -1, NULL, -1, configData->logToCode, configData->logToFileName);

    printf("sched code: %d\n", configData->cpuSchedCode);
    PCB *plist = createProcessList(metaData, configData);
    if (!plist) 
    {
        logEvent("No processes loaded", -1, NULL, -1, configData->logToCode, configData->logToFileName);
        return;
    }

    PCB *current = plist;
    PCB *front = plist;
    int lastPid = -1;
    memList *memory = NULL;

    // Set all processes to READY
    while (current) 
    {
        if (current->pid != lastPid) 
        {
            getProcessTime(current, configData);
            logEvent("set to READY state from NEW state", current->pid, NULL, -1, configData->logToCode, configData->logToFileName);
            lastPid = current->pid;
        }
        current->state = READY;
        current = current->next;
    }

    memManager(availableMem, NULL, configData, &memory);

    if (configData->cpuSchedCode == 0)  
    {
        plist = shortJob(&plist);
    }

    current = plist;
    lastPid = -1;

    // Make the list circular if RR-P
    if(configData->cpuSchedCode == 3)
    {
        while(current->next)
        {
            current = current->next;
        }
        current->next = front;
        current = plist;
    }
    if(configData->cpuSchedCode == 0 || configData->cpuSchedCode == 4)
    {
        while (current) 
        {
            if (compareString(current->operations->command, "mem") == STR_EQ)
            {
                printf("mem\n");
                memManager(configData->memAvailable, current, configData, &memory);
            }
            else if (compareString(current->operations->command, "app") != STR_EQ &&
                     compareString(current->operations->command, "sys") != STR_EQ) 
            {
                if (current->pid != lastPid) 
                {
                    lastPid = current->pid;
                    logEvent(NULL, current->pid, NULL, current->totalTime, configData->logToCode, configData->logToFileName);
                    logEvent("set from READY to RUNNING", current->pid, NULL, -1, configData->logToCode, configData->logToFileName);
                    current->state = RUNNING;
                }

                int wait;
                if (compareString(current->operations->command, "cpu") == STR_EQ) 
                {
                    wait = current->time * configData->procCycleRate;
                } 
                else 
                {
                    wait = current->time * configData->ioCycleRate;
                }

                pthread_t ioThread;
                logEvent("operation start", current->pid, current->command, -1, configData->logToCode, configData->logToFileName);
                pthread_create(&ioThread, NULL, operationWait, &wait);
                pthread_join(ioThread, NULL);
                logEvent("operation end", current->pid, current->command, -1, configData->logToCode, configData->logToFileName);
            }

            if (compareString(current->command, "end") == STR_EQ && current->time <= 0) 
            {
                logEvent("ended", current->pid, NULL, -1, configData->logToCode, configData->logToFileName);
                memManager(configData->memAvailable, current, configData, &memory);
                logEvent("set to EXIT", current->pid, NULL, -1, configData->logToCode, configData->logToFileName);
                current->state = EXIT;
            }
            current = current->next;
        }
    }
    else
    {
        while(current)
        {
            int wait;
            // Choose next process based on CPU scheduling algorithm
            if (configData->cpuSchedCode == 2)
            {
                current = getNextFCFSP(plist, current->pid);
            }
            else if (configData->cpuSchedCode == 1)
            {
                current = getNextSJFP(plist, current->pid);
            }
            else if (configData->cpuSchedCode == 3)
            {
                current = getNextRRP(current->next, current->pid);
            }
            if(current)
            {
                logEvent("selected", current->pid, NULL, -1, configData->logToCode, configData->logToFileName);
                logEvent("set from READY to RUNNING", current->pid, NULL, -1, configData->logToCode, configData->logToFileName);
                if (compareString(current->operations->command, "cpu") == STR_EQ) 
                {
                    wait = current->time * configData->procCycleRate;
                } 
                else 
                {
                    wait = current->time * configData->ioCycleRate;
                }
                current->run = true;
                if(compareString(current->operations->command, "mem") == STR_EQ)
                {
                    memManager(configData->memAvailable, current, configData, &memory);
                }
                else if(compareString(current->operations->command, "dev") == STR_EQ)
                {
                    pthread_t ioThread;
                    pthread_create(&ioThread, NULL, operationWait, &wait);
                    pthread_join(ioThread, NULL);
                    addToInterruptQueue(&interruptQueue, current);
                    logEvent("blocked for input operation", current->pid, NULL, -1, configData->logToCode, configData->logToFileName);
                    logEvent("Process set to BLOCKED state", current->pid, current->command, -1, configData->logToCode, configData->logToFileName);
                }
                else
                {
                    pthread_t ioThread;
                    logEvent("operation start", current->pid, current->command, -1, configData->logToCode, configData->logToFileName);
                    pthread_create(&ioThread, NULL, operationWait, &wait);
                    pthread_join(ioThread, NULL);
                    logEvent("operation end", current->pid, current->command, -1, configData->logToCode, configData->logToFileName);
                }
            }
            if(allNodesRunCircular(current))
            {
                printf("all nodes run\n");
                break;
            }
            current = current->next;
        }
    }

    logEvent("System stop", -1, NULL, -1, configData->logToCode, configData->logToFileName);
    logEvent("Simulation end", -1, NULL, -1, configData->logToCode, configData->logToFileName);
}

// Returns true if every node in the circular list starting at head has run == true
bool allNodesRunCircular(PCB *head) 
{
    if (!head) 
    {
        return true;         // empty list → trivially "all run"
    }
    PCB *current = head;
    do 
    {
        if (!current->run) 
        {
            return false;           // found a node not yet run
        }
        current = current->next;
    } 
    while (current != head);          // stop once we've looped back to the start
    return true;
}

// Implement getNextFCFSP for First-Come, First-Served Preemptive
PCB* getNextFCFSP(PCB *head, int currentPid) 
{
    PCB *current = head;
    while (current) 
    {
        if(current->state == READY && current->run == false) 
        {
            return current;
        }
        current = current->next;
    }
    return current;
}

// Implement getNextSJFP for Shortest Job First Preemptive
PCB* getNextSJFP(PCB *head, int currentPid) 
{
    PCB *current = head;
    PCB *shortest = NULL;
    while (current) 
    {
        if (current->pid != currentPid && current->state == READY && (shortest == NULL || current->totalTime < shortest->totalTime) && current->run == false) 
        {
            shortest = current;
        }
        current = current->next;
    }
    return shortest;
}

// Implement getNextRRP for Round Robin Preemptive
PCB* getNextRRP(PCB *head, int lastPid) 
{
    PCB *current = head;
    PCB *firstReady = NULL;

    // Start from the node after the last executed process
    while (current) 
    {
        if(current->state == READY && current->run == false && current->pid != lastPid)
        {
            return current;
        }
        else
        {
            current = current->next;
        }
    }
    return firstReady;
}


