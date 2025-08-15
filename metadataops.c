#include "metadataops.h"

OpCodeType *addNode(OpCodeType *localPtr, OpCodeType *newNode)
{
	// check if pointer is null
	if(localPtr == NULL)
    {
	    // access memory for new node
        localPtr = (OpCodeType *) malloc(sizeof(OpCodeType));
	    // access ass three values to new node
	    // assign pointer to null
        localPtr->pid = newNode->pid;
        copyString(localPtr->command, newNode->command);
        copyString(localPtr->inOutArg, newNode->inOutArg);
        copyString(localPtr->strArg1, newNode->strArg1);
        localPtr->intArg2 = newNode->intArg2;
        localPtr->intArg3 = newNode->intArg3;
        localPtr->opEndTime = newNode->opEndTime;

        localPtr->nextNode = NULL;
	    // return current local pointer
        return localPtr;
    }
	// assume end of list is not found
    // assign recursive function to currents next linked list
	localPtr->nextNode = addNode(localPtr->nextNode, newNode);
	
	// return current local pointer 
    return localPtr;
}

OpCodeType *clearMetaDataList(OpCodeType *localPtr)
{
	// check if pointer is null
	if(localPtr != NULL)
    {
	    // call recursive function to next pointer
        clearMetaDataList(localPtr->nextNode);
	    // after call, release memory
        free(localPtr);
	    // set pointer to null
        localPtr = NULL;
    }
	// return null to calling function
    return NULL;
}

void displayMetaData(const OpCodeType *localPtr)
{
	// display title with udnerline
	printf("Meta-Data File Display\n");
    printf("----------------------\n\n");
	// loop to end of linked list
    printf("local pid: %s", localPtr->command);
	while(localPtr != NULL)
    {
	    // print leader
	    printf("Op Code: ");
	    // print op code pid
	    printf("/pid: %d", localPtr->pid);
	    // print op code command
	    printf("/cmd: %s", localPtr->command);
	    // check for dev op
	    if(compareString(localPtr->command, "dev") == STR_EQ)
        {
            printf("/io: %s", localPtr->inOutArg);
        }
	    // otherwise assume other than dev op
        else
        {
            printf("/io: N/A");
        }
	    // print first string argument
        printf("\n\t /arg1: %s", localPtr->strArg1);
	    // print first int argument
        printf("/arg2: %d", localPtr->intArg2);
	    // print second int argument 
        printf("/arg3: %d", localPtr->intArg3);
	    // print op end time
        printf("/op endtime: %8.6f", localPtr->opEndTime);
	    // end line
        printf("\n\n");
	    // assign local pointer to next node
        localPtr = localPtr->nextNode;
    }
}

int getCommand(char *cmd, const char *inputStr, int index)
{
	// initialize variables
	int lengthOfCommand = 3;
	// loop across command length
	while(index < lengthOfCommand)
    {
	    // assign character to buffer string
        cmd[index] = inputStr[index];
	    // increment index
        index++;
	    // set next character to null
        cmd[index] = NULL_CHAR;
    }
	// return current index	
    return index;
}

bool getMetaData(const char *fileName,
			OpCodeType **opCodeDataHead, char *endStateMsg)
{
	// initialize variables
    int accessResult, startCount = 0, endCount = 0;
    char dataBuffer[MAX_STR_LEN];
    bool returnState = true;
    OpCodeType *newNodePtr;
    OpCodeType *localHeadPtr = NULL;
    FILE *fileAccessPtr;

	// initialize read only constant
	const char READ_ONLY_FLAG[] = "r";

	// initialize op code data pointer
	*opCodeDataHead = NULL;

	// initialize end state message
    copyString(endStateMsg, "Metadata file upload successful");
	
	// open file
	fileAccessPtr = fopen(fileName, READ_ONLY_FLAG);
	// check for file open failure
	if(fileAccessPtr == NULL)
    {
        copyString(endStateMsg, "Metadata file access error");
	    // return file access error
        return false;
    }
	// check for correct leader
	if(!getStringToDelimiter(fileAccessPtr, COLON, dataBuffer)
        || compareString(dataBuffer, "Start program Meta-data Code") == STR_EQ)
    {
	    // set state message
        copyString(endStateMsg, "Corrupt metadata leader line error");
	    // return corrupt descriptor error
        return false;
    }
	// allocate memory for the temp data structure
	newNodePtr = (OpCodeType *) malloc(sizeof(OpCodeType));
	// get first op command
	accessResult = getOpCommand(fileAccessPtr, newNodePtr);
	// get start and end counts
	startCount = updateStartCount(startCount, newNodePtr->strArg1);
    endCount = updateEndCount(endCount, newNodePtr->strArg1);
	// check for failure of op command
	if(accessResult != COMPLETE_OPCMD_FOUND_MSG)
    {
        printf("clearning list\n");
	    // close file
        fclose(fileAccessPtr);
	    // clear data from structure
        *opCodeDataHead = clearMetaDataList(localHeadPtr);
	    // free temp memory
        free(newNodePtr);
	    // set state message
        copyString(endStateMsg, "Metadata incomplete first op command found");
	    // return false
        return false;
    }
	// loop through other op commands
	while(accessResult == COMPLETE_OPCMD_FOUND_MSG)
    {
	    // add the commands to the linked list
        localHeadPtr = addNode(localHeadPtr, newNodePtr);
	    // get a new op command
        accessResult = getOpCommand(fileAccessPtr, newNodePtr);
	    // update start and end counts
        startCount = updateStartCount(startCount, newNodePtr->strArg1);
        endCount = updateEndCount(endCount, newNodePtr->strArg1);
    }
	// after loop completion check for last op command found
	if(accessResult == LAST_OPCMD_FOUND_MSG)
    { 
	    // check for start and end counts
        if(startCount == endCount)
        {
	    // add last node to linked list
        localHeadPtr = addNode(localHeadPtr, newNodePtr);
	    //  set access result to no error 
        accessResult = NO_ACCESS_ERR;
	    //  check last line
            if(!getStringToDelimiter(fileAccessPtr, PERIOD, dataBuffer)
                || compareString(dataBuffer, "End Program Meta-Data Code")
                            != STR_EQ)
            {
	            //  set access result
                accessResult = MD_CORRUPT_DESCRIPTOR_ERR;
	            // set end state message
                copyString(endStateMsg, "Metadata corrupted descriptor error");
            }
        }
	    // otherwise assume staer and end counts not equal
        else
        {
    	    // close file
            fclose(fileAccessPtr);
	        // clear data
            *opCodeDataHead = clearMetaDataList(localHeadPtr);
	        // free memory
            free(newNodePtr);
	        // set result to error
            accessResult = UNBALANCED_START_END_ERR;
	        // set end state message
            copyString(endStateMsg, "Unbalanced start and end arguments in metadata");
	        // return result
            return false;
        }
    }
	// otherwise assume didnt find end
	else
    {
	    // set end state message
        copyString(endStateMsg, "Corrupted metadata op code");

        returnState = false;
    }

	// check for errors
	if(accessResult != NO_ACCESS_ERR)
    {
	    // clear the list 
        localHeadPtr = clearMetaDataList(localHeadPtr);

    }
	// close file
	fclose(fileAccessPtr);
	// clear memory
	free(newNodePtr);
	// assign temp local head pointer
	*opCodeDataHead = localHeadPtr;
	// return access result
    return returnState;
}

int getNumberArg(int *number, const char *inputStr, int index)
{
	// initialize variables
	bool foundDigit = false;
    *number = 0;
    int multiplier = 1;

	// loop to skip white space
	while(inputStr[index] <= SPACE || inputStr[index] == COMMA)
    {
	    // increment index 
        index++;
    }
	
	// loop across string length
	while(isDigit(inputStr[index]) == true &&
                        inputStr[index] != NULL_CHAR)
    {
	    // set digital found flag
        foundDigit = true;
	    // assign digit to output
        (*number) = (*number) * multiplier + inputStr[index] - '0';
	    // increment index and multiplier
        index++;
        multiplier = 10;
    }
	// check for digit not found
	if(!foundDigit)
    {
	    // set number to BAD_ARG_VAL
        *number = BAD_ARG_VAL;
    }
	
	// return current index
    return index;
}

OpCodeMessages getOpCommand(FILE *filePtr, OpCodeType *inData)
{
    // initialize local constants
    const int MAX_CMD_LENGTH = 5;
    const int MAX_ARG_STR_LENGTH = 15;


	// initialize vraiables
	int numBuffer = 0;
    char strBuffer[STD_STR_LEN];
    char cmdBuffer[MAX_CMD_LENGTH];
    char argStrBuffer[MAX_ARG_STR_LENGTH];
    int runningStringIndex = 0;
    bool arg2FailureFlag = false;
    bool arg3FailureFlag = false;


	// get whole command as string and check success
	if(getStringToDelimiter(filePtr, SEMICOLON, strBuffer))
    {
	    // get three letter command
        runningStringIndex = getCommand(cmdBuffer, strBuffer, 
                                            runningStringIndex);
	    // assign op to node
        copyString(inData->command, cmdBuffer);
    }
    

    else
    {
	    // set pointer to data structure to null
        inData = NULL;
	    // return op access failure
        return OPCMD_ACCESS_ERR;
    }
	// verify op command
	if(!verifyValidCommand(cmdBuffer))
    {
	    // return op command error
        return CORRUPT_OPCMD_ERR;
    }
	// set off struct values that may not be initialized
    inData->pid = 0;
    inData->inOutArg[0] = NULL_CHAR;
    inData->intArg2 = 0;
    inData->intArg3 = 0;
    inData->opEndTime = 0.0;
    inData->nextNode = NULL;
	
	// check for device command
	if(compareString(cmdBuffer, "dev") == STR_EQ)
    {
	    // get in/out argument
        runningStringIndex = getStringArg(argStrBuffer, strBuffer, 
                                            runningStringIndex);
	    // check correct argument
        if(compareString(argStrBuffer, "in") == STR_EQ          
                && compareString(argStrBuffer, "out") == STR_EQ)
        {
	        // return argument error
            return CORRUPT_OPCMD_ARG_ERR;
        }
	
    }
	// get first string argument
	runningStringIndex = getStringArg(argStrBuffer,
                                    strBuffer, runningStringIndex);
	// set device in out argument
	copyString(inData->strArg1, argStrBuffer);
	// check for legit first string argument
	if(!verifyFirstStringArg(argStrBuffer))
    {
	    // return argument error
        return CORRUPT_OPCMD_ARG_ERR;
    }
	// check for last command found

	if(compareString(inData->command, "sys") == STR_EQ
                    && compareString(inData->strArg1, "end") == STR_EQ)
    {
	    // return last op command found
        return LAST_OPCMD_FOUND_MSG;
    }
	
	// check for app start seconds after argument
	if(compareString(inData->command, "app") == STR_EQ 
                        && compareString(inData->strArg1, "start") == STR_EQ)
    {
	    // get number argument
        runningStringIndex = getNumberArg(&numBuffer, 
                                        strBuffer, runningStringIndex);
	    // check for failed access
        if(numBuffer <= BAD_ARG_VAL)
        {
	        // set failure flag
            arg2FailureFlag = true;
        }
	
	    // set first int argument to number
        inData->intArg2 = numBuffer;
    }
	// check for cpu cycle time
	else if(compareString(inData->command, "cpu") == STR_EQ)
    {
	    // get number argument
        runningStringIndex = getNumberArg(&numBuffer, 
                                        strBuffer, runningStringIndex);
	    // check for failed number access
        if(numBuffer <= BAD_ARG_VAL)
        {
	        // set failure flag
            arg2FailureFlag = true;
        }

	    // set first argument ro number
        inData->intArg2 = numBuffer;
    }
	// check for divice cycle time
	else if(compareString(inData->command, "dev") == STR_EQ)
    {
	    // get number argument
        runningStringIndex = getNumberArg(&numBuffer, 
                                        strBuffer, runningStringIndex);
	    // check for failed number access
        if(numBuffer <= BAD_ARG_VAL)
        {
            arg2FailureFlag = true;
        }
	    // set first int argument to number
        inData->intArg2 = numBuffer;
    }
	// check for base and offset
    else if(compareString(inData->command, "mem") == STR_EQ)
    {
	    // get number argument for base
        runningStringIndex = getNumberArg(&numBuffer, 
                                        strBuffer, runningStringIndex);
	    // check for failed number access
        if(numBuffer <= BAD_ARG_VAL)
        {
            // set failure flag
            arg2FailureFlag = true;
        }
            
	    // set first in argument to number
        inData->intArg2 = numBuffer;
	    // get number argument for offset
	    runningStringIndex = getNumberArg(&numBuffer, 
                                        strBuffer, runningStringIndex);
	    // check for fail
	    if(numBuffer <= BAD_ARG_VAL)
        {
            // set failure flag
            arg3FailureFlag = true;
        }	
	    // set second int argument to number
        inData->intArg3 = numBuffer;
    }
	// check int args for upload failure
	if(arg2FailureFlag || arg3FailureFlag)
    {
	    // return corrupt op command error
        return CORRUPT_OPCMD_ARG_ERR;
    }
	// return complete op command found message
    return COMPLETE_OPCMD_FOUND_MSG;
}

int getStringArg(char *strArg, const char *inputStr, int index)
{
	// initialize variables
	int localIndex = 0;
	// loop to skip white space
	while(inputStr[index] <= SPACE || inputStr[index] == COMMA)
    {
	    // increment index
        index++;
    }
	
	// loop across string length
	while(inputStr[index] != COMMA && inputStr[index] != NULL_CHAR)
    {
	    // assign character from input string
        strArg[localIndex] = inputStr[index];
	    // increment index
        index++;
        localIndex++;
	    // set next character to NULL character
        strArg[localIndex] = NULL_CHAR;
    }
	// return current index
    return index;
}

bool isDigit(char testChar)
{
	return(testChar >= '0' && testChar <= '9');
}

int updateEndCount(int count, const char *opString)
{
	// check for end
	if(compareString(opString, "end") == STR_EQ)
    {
	    // reutrn incremented count
        return count + 1;
    }
	// otherwise return unchanged end count
    return count;
}

int updateStartCount(int count, const char *opString)
{
	// check for start in o pstring
	if(compareString(opString, "start") == STR_EQ)
    {
	    // reutrn incremented count
        return count + 1;
    }
	// otherwise return unchanged end count
    return count;
}

bool verifyFirstStringArg(const char *strArg)
{
	return(compareString(strArg, "access") == STR_EQ ||
    compareString(strArg, "allocate") == STR_EQ ||
    compareString(strArg, "end") == STR_EQ ||
    compareString(strArg, "ethernet") == STR_EQ ||
    compareString(strArg, "hard drive") == STR_EQ ||
    compareString(strArg, "keyboard") == STR_EQ ||
    compareString(strArg, "monitor") == STR_EQ ||
    compareString(strArg, "printer") == STR_EQ ||
    compareString(strArg, "process") == STR_EQ ||
    compareString(strArg, "serial") == STR_EQ ||
    compareString(strArg, "sound signal") == STR_EQ ||
    compareString(strArg, "start") == STR_EQ ||
    compareString(strArg, "usb") == STR_EQ ||
    compareString(strArg, "video signal") == STR_EQ);
}

bool verifyValidCommand(char *testCmd)
{
	return(compareString(testCmd, "sys") == STR_EQ ||
    compareString(testCmd, "app") == STR_EQ ||
    compareString(testCmd, "cpu") == STR_EQ ||
    compareString(testCmd, "mem") == STR_EQ ||
    compareString(testCmd, "dev") == STR_EQ);
}
