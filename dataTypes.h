#ifndef DATATYPES_H
#define DATATYPES_H

#include <stdio.h>
#include <stdbool.h>
#include "standardConstants.h"

typedef enum
{
	CMD_STR_LEN = 5,
	IO_ARG_STR_LEN = 5,
	STR_ARG_LEN = 15,
} OpCodeArrayCapacity;

typedef enum 
{
	NEW,
	READY,
	RUNNING,
	BLOCKED,
	EXIT
} ProcessState;

#endif