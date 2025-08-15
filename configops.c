#include "configops.h"

ConfigDataType *clearConfigData(ConfigDataType *configData)
{
	// check that config data pointer is not null
	if(configData != NULL)
	{	
		// free data structure memory
		free(configData);
		// set config pointer to null
		configData = NULL;
	} 
	return NULL;
}

void configCodeToString(int code, char *ourString)
{
	// define array with items and 10 lenght
	char displayStrings[8][10] = { 
	"Both", "SRTF-P", "FCFS-P", "RR-P", "FCFS-N", "Monitor", "File", "SJF-N"};	
	// copy string to return perameter
	copyString(ourString, displayStrings[code]);
}

void displayConfigData(ConfigDataType *configData)
{
	// initialize varaibles
	char displayString[STD_STR_LEN];
	// print lines of display for all member values
	printf("config file display\n");
	printf("-------------------\n");
	printf("Version                    : %3.2f\n", configData->version);
	printf("Program file name          : %s\n", configData->metaDataFileName);
	configCodeToString(configData->cpuSchedCode, displayString);
	printf("CPU scheduling code        : %s\n", displayString);
	printf("Quantum cycles             : %d\n", configData->quantumCycles);
	printf("Memory Display             : ");

	if(configData->memDisplay)
	{
		printf("On\n");
	}
	else
	{
		printf("Off\n");
	}

	printf("Memory Available      	   : %d\n", configData->memAvailable);
	printf("Processor Cycle Time (msec): %d\n", configData->procCycleRate);
	printf("I/O Cycle Time (msec)      : %d\n", configData->ioCycleRate);
	configCodeToString(configData->logToCode, displayString);
	printf("Log to selection           : %s\n", displayString);
	printf("Log file name              : %s\n\n", configData->logToFileName);
}

bool getConfigData(const char *fileName,
					ConfigDataType **configData, char *endStateMsg)
{

	// set constant number of data lines
	const int NUM_DATA_LINES = 10;

	// set read only constant
	const char READ_ONLY_FLAG[] = "r";

	// declare other variables
	FILE *fileAccessPtr;
	char dataBuffer[MAX_STR_LEN], lowerCaseDataBuffer[MAX_STR_LEN];
	int intData, dataLineCode, lineCtr = 0;
	double doubleData;
	ConfigDataType *tempData;
	
	// set EndStateMsg
	char testMsg[] = "Configuration file upload successful";
	copyString(endStateMsg, testMsg);

	// initialize config data pointer in case of return error
	*configData = NULL;

	// open file
	fileAccessPtr = fopen(fileName, READ_ONLY_FLAG);

	// check for file open failure
	if(fileAccessPtr == NULL)
	{
		// set end state message to configfile access error
		char testMsg[] = "configuration file access error";
		copyString(endStateMsg, testMsg);

		// return file access error
		return false;
	}

	// get first line and check for failure
	if(!getStringToDelimiter(fileAccessPtr, COLON, dataBuffer)
		|| compareString(dataBuffer, 
			"Start Simulator Configuration File") != STR_EQ)
	{
		// close file access
		fclose(fileAccessPtr);
		// set end state message
		copyString(endStateMsg, "Corrupt configuration leader line error");
		// return corrupt file data
		return false;
	}
	// create temp pointer to config data structure
	tempData = (ConfigDataType *) malloc(sizeof(ConfigDataType));
	
	// loop to end of config data items
	while(lineCtr < NUM_DATA_LINES)
	{
		// get line leader check for failure
		if(!getStringToDelimiter(fileAccessPtr, COLON, dataBuffer))
		{
			// free temp struct memory
			free(tempData);

			// close file access
			fclose(fileAccessPtr);
			
			// set end state message to line capture failure
			copyString(endStateMsg, 
				"Configuration data leader line capture error");
			// return incomplete file error
			return false;
		}

		// strip trailing spaces of config leader lines
		skipTrailingSpaces(dataBuffer);

		// check for data line found
		dataLineCode = getDataLineCode(dataBuffer);
		if(dataLineCode != CFG_CORRUPT_PROMPT_ERR)
		{
			// get data value
			
			// check for version number (double)
			if(dataLineCode == CFG_VERSION_CODE)
			{
				// get version number
				fscanf(fileAccessPtr, "%lf", &doubleData);
			}
			// otherwise check for metaData file names
			else if(dataLineCode == CFG_MD_FILE_NAME_CODE
				|| dataLineCode == CFG_LOG_FILE_NAME_CODE
				|| dataLineCode == CFG_CPU_SCHED_CODE
				|| dataLineCode == CFG_LOG_TO_CODE
				|| dataLineCode == CFG_MEM_DISPLAY_CODE)
			{
				// get string input
				fscanf(fileAccessPtr, "%s", dataBuffer);
				// set string to lower case for testing
				setStringToLowerCase(lowerCaseDataBuffer, dataBuffer);
			}
			// otherwise assume int data
			else
			{
		
				// get int input
				fscanf(fileAccessPtr, "%d", &intData);
			}
		
			// check for data value in range
			if(valueInRange(dataLineCode, intData, doubleData,
						lowerCaseDataBuffer))
			{
				// align to data pointer depending on config item
				switch(dataLineCode)
				{
					case CFG_VERSION_CODE:
						
						tempData->version = doubleData;
						break;	
					
					case CFG_MD_FILE_NAME_CODE:

						copyString(tempData->metaDataFileName, dataBuffer);	
						break;
			
					case CFG_CPU_SCHED_CODE:

						tempData->cpuSchedCode = 
								getCpuSchedCode(lowerCaseDataBuffer);
						break;

					case CFG_QUANT_CYCLES_CODE:
					
						tempData->quantumCycles = intData;
						break;

					case CFG_MEM_DISPLAY_CODE:

						tempData->memDisplay = 
							compareString(lowerCaseDataBuffer, "on") == 0;
						break;

					case CFG_MEM_AVAILABLE_CODE:

						tempData->memAvailable = intData;
						break;

					case CFG_PROC_CYCLES_CODE:

						tempData->procCycleRate = intData;
						break;

					case CFG_IO_CYCLES_CODE:

						tempData->ioCycleRate = intData;
						break;

					case CFG_LOG_TO_CODE:

						tempData->logToCode = 
							getLogToCode(lowerCaseDataBuffer);
						break;

					case CFG_LOG_FILE_NAME_CODE:

						copyString(tempData->logToFileName, lowerCaseDataBuffer);
						break;
				}
			}
			
			// otherwise assume data out of range
			else
			{
				// free temp struct memory
				free(tempData);
				// close file access
				fclose(fileAccessPtr);
				// set end state message to config data out of range
				copyString(endStateMsg, "Configuration item out of range");
				// return data out of range
				return false;
			}
		}
		
		// increment line counter
		lineCtr++;
	}
	// aquire end of sim config string
	if(!getStringToDelimiter(fileAccessPtr, PERIOD, dataBuffer) ||
		compareString(dataBuffer, "End Simulation Configuration File") == STR_EQ)
	{
		// free temp struct memory
		free(tempData);
		// close file access
		fclose(fileAccessPtr);
		// set state message to corrupt config end line
		copyString(endStateMsg, "Configuration end line capture error");

		return false;
	}

	// test for file only output so memory diagnostics do not display
	tempData->memDisplay = tempData->memDisplay && 
			tempData->logToCode != LOGTO_FILE_CODE;	
	
	// assign temp pointer to return peramiter
	*configData = tempData;
	// close file access
	fclose(fileAccessPtr);
	// return no error code
	
	return true;
}

ConfigDataCodes getCpuSchedCode(const char *lowerCaseStr)
{
	ConfigDataCodes returnVal = CPU_SCHED_FCFS_N_CODE;

	if(compareString(lowerCaseStr, "sjf-n") == STR_EQ)
	{
		returnVal = CPU_SCHED_SJF_N_CODE;
	}

	if(compareString(lowerCaseStr, "fcfs-p") == STR_EQ)
	{
		returnVal = CPU_SCHED_FCFS_P_CODE;
	}

	if(compareString(lowerCaseStr, "rr-p") == STR_EQ)
	{
		returnVal = CPU_SCHED_RR_P_CODE;
	}

	if(compareString(lowerCaseStr, "srtf-p") == STR_EQ)
	{
		returnVal = CPU_SCHED_SRTF_P_CODE;
	}
	return returnVal;
}

ConfigCodeMessages getDataLineCode(const char *dataBuffer)
{
	// return appropriate code depending on prompt string
	if(compareString(dataBuffer, "Version/Phase") == 0)
	{
		return CFG_VERSION_CODE;
	}

	if(compareString(dataBuffer, "File Path") == STR_EQ)
	{
		return CFG_MD_FILE_NAME_CODE;
	}

	if(compareString(dataBuffer, "CPU Scheduling Code") == STR_EQ)
	{
		return CFG_CPU_SCHED_CODE;
	}

	if(compareString(dataBuffer, "Quantum Time (cycles)") == STR_EQ)
	{
		return CFG_QUANT_CYCLES_CODE;
	}

	if(compareString(dataBuffer, "Memory Display (On/Off)") == STR_EQ)
	{
		return CFG_MEM_DISPLAY_CODE;
	}

	if(compareString(dataBuffer, "Memory Available (KB)") == STR_EQ)
	{
		return CFG_MEM_AVAILABLE_CODE;
	}

	if(compareString(dataBuffer, "Processor Cycle Time (msec)") == STR_EQ)
	{
		return CFG_PROC_CYCLES_CODE;
	}

	if(compareString(dataBuffer, "I/O Cycle Time (msec)") == STR_EQ)
	{
		return CFG_IO_CYCLES_CODE;
	}
	
	if(compareString(dataBuffer, "Log To") == STR_EQ)
	{
		return CFG_LOG_TO_CODE;
	}

	if(compareString(dataBuffer, "Log File Path") == STR_EQ)
	{
		return CFG_LOG_FILE_NAME_CODE;
	}
	// return corrupt leader line error code
	return CFG_CORRUPT_PROMPT_ERR;
}

ConfigDataCodes getLogToCode(const char *lowerCaseLogToStr)
{
	// initialize function

	// check for both
	ConfigDataCodes returnVal = LOGTO_MONITOR_CODE;
	// check for file
	if(compareString(lowerCaseLogToStr, "file") == STR_EQ)
	{
		returnVal = LOGTO_FILE_CODE;
	}
	// check for both
	if(compareString(lowerCaseLogToStr, "both") == STR_EQ)
	{
		returnVal = LOGTO_BOTH_CODE;
	}
	// return selected code
	return returnVal;
}

void skipTrailingSpaces(char *str)
{
	// initialize index to length of string - 1
	int index = getStringLength(str) - 1;
	// loop while space is found at end of string
	while(str[index] == SPACE)
	{
	// ser element to NULL_CHARACTER
	str[index] = NULL_CHAR;
	// decrement index
	index--;
	}
 	// end loop from end of string
}

bool valueInRange(int lineCode, int intVal,
			double doubleVal, const char *lowerCaseStringVal)
{
	// initialize function
	
	// set test results to true
	bool result = true;
	// use line code to identify prompt line
	switch(lineCode)
	{
		case CFG_VERSION_CODE:
			if(doubleVal < 0.00 || doubleVal > 10.00)
			{
				result = false;
			}
			break;

		case CFG_CPU_SCHED_CODE:
			if(compareString(lowerCaseStringVal, "fcfs-n") == STR_EQ &&
				compareString(lowerCaseStringVal, "sjf-n") == STR_EQ &&
				compareString(lowerCaseStringVal, "srtf-p") == STR_EQ &&
				compareString(lowerCaseStringVal, "fcfs-p") == STR_EQ &&
				compareString(lowerCaseStringVal, "rr-p") == STR_EQ)
			{
				result = false;
			}
			break;
		
		case CFG_QUANT_CYCLES_CODE:
			if(intVal < 0 || intVal > 100)
			{
				result = false;
			}
			break;

		case CFG_MEM_DISPLAY_CODE:
			if(compareString(lowerCaseStringVal, "On") == STR_EQ &&
				compareString(lowerCaseStringVal, "Off") == STR_EQ)
			{
				result = false;
			}
			break;

		case CFG_MEM_AVAILABLE_CODE:
			if(intVal < 1024 || intVal > 102400)
			{
				result = false;
			}
			break;

		case CFG_PROC_CYCLES_CODE:
			if(intVal < 1 || intVal > 100)
			{
				result = false;
			}
			break;

		case CFG_IO_CYCLES_CODE:
			if(intVal < 1 || intVal > 1000)
			{
				result = false;
			}
			break;

		case CFG_LOG_TO_CODE:
			if(compareString(lowerCaseStringVal, "both") == STR_EQ &&
				compareString(lowerCaseStringVal, "monitor") == STR_EQ && 
				compareString(lowerCaseStringVal, "file") == STR_EQ)
				{
					result = false;
				}
				break;	
	}
	// return result
	return result;
}
