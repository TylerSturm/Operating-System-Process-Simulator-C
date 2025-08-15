#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "metadataops.h"
#include "configops.h"
#include "stringUtils.h"
#include "simtimer.h"
#include "dataTypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_QUEUE_SIZE 100
#define INTERRUPT_QUEUE_SIZE 20
#define IO_INTERRUPT 1

// Process Control Block struct
typedef struct PCB {
    int pid;
    ProcessState state;
    OpCodeType *operations;
    struct PCB *next;
    char command[MAX_STR_LEN];
    double time;
    double totalTime;
    double remainingTime;
    int programCounter;
    int waitingForIO;
    int isStarted;
    bool run;
} PCB;

// Interrupt list struct
typedef struct Interrupt {
    int interruptID;
    PCB *process;
    double interruptTime;
    char interruptType[50];
    struct Interrupt *next;
} Interrupt;

// Memory allocation list struct
typedef struct memList {
    int memStart;
    int memEnd;
    int pid;
    struct memList *next;
} memList;

// function prototypes
void *operationWait(void *arg);
void logEvent(const char *message, int pid, const char *operation, int remainingTime, int logTo, const char *fileName);
PCB* createProcessList(OpCodeType *metaData, ConfigDataType *configData);
void memManager(int availableMem, PCB *processList, ConfigDataType *configData, memList **memory);
void getProcessTime(PCB *processList, ConfigDataType *configData);
PCB* shortJob(PCB **head);
PCB* getNextProcess(PCB *readyQueue, ConfigDataType *configData);
void runCpuIdle(ConfigDataType *configData);
void addToInterruptQueue(Interrupt **head, PCB *process);
void handleCommand(const char *command, PCB *process, ConfigDataType *configData);
void runSim(ConfigDataType *configData, OpCodeType *metaData);
bool allNodesRunCircular(PCB *head);
PCB* getNextFCFSP(PCB *head, int currentPid);
PCB* getNextSJFP(PCB *head, int currentPid);
PCB* getNextRRP(PCB *head, int lastPid);

#endif 
