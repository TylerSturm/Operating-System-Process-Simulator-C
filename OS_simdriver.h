#ifndef SIMDRIVER_H
#define SIMDRIVER_H

//header files
#include <stdio.h>
#include "dataTypes.h"
#include "stringUtils.h"
#include "metadataops.h"
#include "configops.h"
#include "simulator.h"

typedef enum 
{ 
    MIN_NUM_ARGS = 3, 
    LAST_FOUR_LETTERS = 4
} PRGM_CONSTANTS;

typedef struct 
{
    bool programRunFlag;
    bool configDisplayFlag;
    bool mdDisplayFlag;
    bool runSimFlag;

    char fileName[STD_STR_LEN];
} CmdLineData;

int main(int argc, char **argv);
bool processCmdLine(int numArgs, char **strVector, CmdLineData *clDataPtr);
void showCommandLineFormat();
void clearCmdLineStruct(CmdLineData *clDataPtr);

#endif