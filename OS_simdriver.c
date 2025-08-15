#include "OS_simdriver.h"

int main(int argc, char **argv)
{
	// initialize program
	
	// initialize variables
	ConfigDataType *configDataPtr = NULL;
	OpCodeType *metaDataPtr = NULL;
	char errorMessage[MAX_STR_LEN];
	CmdLineData cmdLineData;
	bool configUploadSuccess = false;

	// show title
	printf("\nSimulator program\n");
	printf("================\n\n");
	// check for progaram run
	if(processCmdLine(argc, argv, &cmdLineData))
	{	
		// upload config file and check for success
		if(getConfigData(cmdLineData.fileName,
				&configDataPtr, errorMessage))
		{
			// check config display flag
			if(cmdLineData.configDisplayFlag)
			{
			// display config data
				displayConfigData(configDataPtr);
			}
			// set config upload success flag
			configUploadSuccess = true;
		}
		// otherwise asume config file upload failure
		else
		{	
			// show error message
			printf("Config Upload Error: %s, Program aborted\n\n", 
								errorMessage);
		}

		// check for config success and need meta data
		if(configUploadSuccess &&
				(cmdLineData.mdDisplayFlag || cmdLineData.runSimFlag))
		{
			if(getMetaData(configDataPtr->metaDataFileName,
						&metaDataPtr, errorMessage))
			{
				// check meta data display flag
				if(cmdLineData.mdDisplayFlag)
				{	
					//  display meta data
					displayMetaData(metaDataPtr);
				}
			}
				// check run simulator flag
				if(cmdLineData.runSimFlag)
				{
					// run simulator
					runSim(configDataPtr, metaDataPtr);
				}
						
			// otherwise assume meta data upload failure
			else
			{
				// show error message
				printf("Metadata Upload Error: %s, program aborted\n", errorMessage);
			}
		}			
		// end check for meta data
		
		// clean up config data
		configDataPtr = clearConfigData(configDataPtr);
		// clean up meta data
		metaDataPtr = clearMetaDataList(metaDataPtr);
	}
	// end check for command line
	
	// otherwise assume command line failure
	else
	{
		// show command line argument required
		showCommandLineFormat(); 
	}	
	// show end program
	printf("Simulation Program end\n\n");
	
	// return success
	return 0; 
}

bool processCmdLine(int numArgs, char **strVector, CmdLineData *clDataPtr)
{
	// initialize function/varaibles
	
		// initialize structure to defaults
	clearCmdLineStruct(clDataPtr);
		// initialize success flags to false 
	bool atLeastOneSwitchFlag = false;
	bool correctConfigFileFlag = false;
		// initialize first arg index to one
	int argIndex = 1;
		// declare other variables
	int fileStrLen, fileStrSubloc;
	// must have prog name, at least one switch and config file names
	if(numArgs >= MIN_NUM_ARGS)
	{
		// loop acorss args starting at 1 and program run flag 
		while(argIndex < numArgs)
		{
			// check for -dc (display config flag)
			if(compareString(strVector[argIndex], "-dc") == STR_EQ)
			{
				// set config display flag
				clDataPtr->configDisplayFlag = true;
				// set at least one switch flag
				atLeastOneSwitchFlag = true;
			}
			// otherwise check for -dm
			else if(compareString(strVector[argIndex], "-dm") == STR_EQ)
			{
				// set meta data display flag
				clDataPtr->mdDisplayFlag = true;
				// set at least one switch flag
				atLeastOneSwitchFlag = true;
			}
			// otherwise check for -rs (run simulator)
			else if(compareString(strVector[argIndex], "-rs") == STR_EQ)
			{
				// set simulator flag
				clDataPtr->runSimFlag = true;
				// set at least one switch flag
				atLeastOneSwitchFlag = true;
			}
			// otherwise check for file name ending in cfg
			else
			{
			// find lengths to verify file name
				fileStrLen = getStringLength(strVector[numArgs - 1]);
				fileStrSubloc = 
					findSubString(strVector[numArgs - 1], ".cnf");

				// check for file existance and correct file forma
				if(fileStrSubloc != SUBSTRING_NOT_FOUND
					&& fileStrSubloc == fileStrLen - LAST_FOUR_LETTERS)
				{
					// set file name to variable
					copyString(clDataPtr->fileName, 
						strVector[numArgs - 1]);
					// set success flag to true
					correctConfigFileFlag = true;

				}
				// otheriwse assume bad config file name
				else
				{
				// reset struct and correct config file
					clearCmdLineStruct(clDataPtr);
				}
			}	
			// update arg index
			argIndex++;
		}
		// end arg loop
	}
	// end test for min num of command line arguments
	return atLeastOneSwitchFlag && correctConfigFileFlag;
}

void showCommandLineFormat()
{
	// display command line format
	printf("Command Line Format:\n");
	printf("    sin_0x [-dc] [-dm] [-rs] <config file name>\n");
	printf("    -dc [optional] displays configuration data\n");
	printf("    -dm [optional] displays meta data\n");
	printf("    -rs [optional] runs simulator\n");
	printf("    required config file name\n");
	// void function no return
}

void clearCmdLineStruct(CmdLineData *clDataPtr)
{
	// set all struct members to default
	clDataPtr->programRunFlag = false;
	clDataPtr->configDisplayFlag = false;
	clDataPtr->mdDisplayFlag = false;
	clDataPtr->runSimFlag = false;
	clDataPtr->fileName[0] = NULL_CHAR;
}