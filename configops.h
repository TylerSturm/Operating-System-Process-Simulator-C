#ifndef CONFIGOPS_H
#define CONFIGOPS_H

#include "standardConstants.h"
#include "dataTypes.h"
#include "stringUtils.h"
#include <stdio.h>
#include <stdlib.h>
//#include "simulator.h"

// enums
typedef enum
{
	CFG_FILE_ACCESS_ERR,
	CFG_CORRUPT_DESCRIPTOR_ERR,
	CFG_DATA_OUT_OF_RANGE_ERR,
	CFG_VERSION_CODE,
	CFG_COPPUPT_PROMPT_ERR,
	CFG_MD_FILE_NAME_CODE,
	CFG_CPU_SCHED_CODE,
	CFG_QUANT_CYCLES_CODE,
	CFG_MEM_DISPLAY_CODE,
	CFG_MEM_AVAILABLE_CODE,
	CFG_PROC_CYCLES_CODE,
	CFG_IO_CYCLES_CODE,
	CFG_LOG_TO_CODE,
	CFG_LOG_FILE_NAME_CODE,
    CFG_CORRUPT_PROMPT_ERR,
    CFG_PROG_CYCLES_CODE,
    CFG_LOG_TO_FILE_NAME_CODE } ConfigCodeMessages;

	// both to file file to monitor monitor to both
typedef enum
{
	CPU_SCHED_SJF_N_CODE,
	CPU_SCHED_SRTF_P_CODE,
	CPU_SCHED_FCFS_P_CODE,
	CPU_SCHED_RR_P_CODE,
	CPU_SCHED_FCFS_N_CODE,
	LOGTO_MONITOR_CODE,
	LOGTO_FILE_CODE,
	LOGTO_BOTH_CODE,
	NON_PREEMPTIVE_CODE,
	PREEMPTIVE_CODE } ConfigDataCodes;

typedef struct 
{
    double version;
    char metaDataFileName[MAX_STR_LEN];
    int quantumCycles;
    bool memDisplay;
    int memAvailable;
    int procCycleRate;
    int ioCycleRate;
    char logToFileName[MAX_STR_LEN];
    int ioCyclesRate;
	int logToCode;
	int cpuSchedCode;
	struct Interrupt *interruptQueue;
} ConfigDataType;

ConfigDataType *clearConfigData(ConfigDataType *configData);
void configCodeToString(int code, char *ourString);
void displayConfigData(ConfigDataType *configData);
bool getConfigData(const char * fileName,
			ConfigDataType **configData, char *endStateMsg);
ConfigDataCodes getCpuSchedCode(const char *lowerCaseStr);
ConfigCodeMessages getDataLineCode(const char *dataBuffer);
ConfigDataCodes getLogToCode(const char *lowerCaseLogToStr);
void skipTrailingSpaces(char *str);
bool valueInRange(int lineCode, int intVal,
			double doubleVal, const char *lowerCaseStringVal);

#endif