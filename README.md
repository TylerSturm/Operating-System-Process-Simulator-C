# Operating System Simulator

A comprehensive C-based operating system simulator that models key OS concepts including process scheduling, memory management, CPU/IO operations, and interrupt handling. This simulator demonstrates practical implementation of various scheduling algorithms and resource management techniques found in real operating systems.

## Overview

This project implements a functional OS simulator capable of:
- **Process Management**: Creating and managing process control blocks (PCBs) with various states
- **CPU Scheduling**: Supporting multiple scheduling algorithms (FCFS, SJF, RR, SRTF)
- **Memory Management**: Allocating and tracking memory for processes
- **I/O Operation Handling**: Simulating interrupt-driven I/O operations with dedicated threads
- **Event Logging**: Comprehensive logging to console and/or file output
- **Performance Analysis**: Accurate timing simulation for CPU and I/O operations

## Features

### Supported CPU Scheduling Algorithms
- **FCFS-N** (First Come First Served - Non-Preemptive)
- **SJF-N** (Shortest Job First - Non-Preemptive)
- **RR-P** (Round Robin - Preemptive with quantum time slice)
- **FCFS-P** (First Come First Served - Preemptive)
- **SRTF-P** (Shortest Remaining Time First - Preemptive)

### Memory Management
- Dynamic memory allocation tracking for processes
- Memory block management and allocation verification
- Configurable total available memory

### I/O and Interrupt Handling
- Asynchronous I/O operations using POSIX threads
- Interrupt queue management
- Support for various I/O device types (serial, keyboard, monitor, hard drive, etc.)

### Logging Options
- **Monitor**: Output to console/stdout
- **File**: Output to specified log file
- **Both**: Simultaneous console and file logging

## Project Structure

```
├── OS_simdriver.c/h       # Main program driver and command-line interface
├── simulator.c/h          # Core simulation engine and scheduling logic
├── configops.c/h          # Configuration file parsing and management
├── metadataops.c/h        # Metadata file parsing and operation management
├── dataTypes.h            # Data type definitions (PCB, process states, etc.)
├── simtimer.c/h           # Timer functionality for simulation timing
├── stringUtils.c/h        # String parsing and utility functions
├── standardConstants.h    # Global constants and macro definitions
├── config0.cnf            # Example configuration file
├── metadata.mdf           # Example metadata/program file
└── sim04_mf               # Compiled executable
```

## Data Structures

### Process Control Block (PCB)
Represents a process in the simulator:
```c
typedef struct PCB {
    int pid;                    // Process ID
    ProcessState state;         // NEW, READY, RUNNING, BLOCKED, or EXIT
    OpCodeType *operations;     // Linked list of operations to execute
    double time;                // Current elapsed time
    double totalTime;           // Total time needed
    double remainingTime;       // Time remaining for this process
    int programCounter;         // Current operation index
    int waitingForIO;          // Flag for I/O blocking
    int isStarted;             // Flag for process start
    bool run;                  // Running state flag
    // ... other fields
} PCB;
```

### Process States
- **NEW**: Process created but not yet ready
- **READY**: Process ready to run, waiting for CPU
- **RUNNING**: Process actively executing on CPU
- **BLOCKED**: Process waiting for I/O operation to complete
- **EXIT**: Process completed execution

## Configuration File Format

The simulator reads a `.cnf` configuration file with the following parameters:

```
Start Simulator Configuration File:
Version/Phase              : 1.05
File Path                  : metadata.mdf
CPU Scheduling Code        : FCFS-N
Quantum Time (cycles)      : 3
Memory Available (KB)      : 11100
Memory Display (On/Off)    : On
Processor Cycle Time (msec): 10
I/O Cycle Time (msec)      : 20
Log To                     : Both
Log File Path              : logfile_1.lgf
End Simulator Configuration File.
```

**Parameter Descriptions:**
- `Version/Phase`: Configuration file version number
- `File Path`: Path to metadata file containing process operations
- `CPU Scheduling Code`: Scheduling algorithm to use
- `Quantum Time`: Time slice for round-robin scheduling
- `Memory Available`: Total system memory in KB
- `Memory Display`: Whether to display memory allocation details
- `Processor Cycle Time`: Time (msec) per CPU cycle
- `I/O Cycle Time`: Time (msec) per I/O cycle
- `Log To`: Output destination (Monitor, File, or Both)
- `Log File Path`: Output file path (if logging to file)

## Metadata File Format

The metadata file describes operations for each process:

```
Start Program Meta-Data Code:
sys start
app start, 0
dev in, serial, 28
cpu process, 10
mem allocate, 4000, 2000
dev out, video signal, 42
app end
End Program Meta-Data Code.
```

**Operation Types:**
- `sys start/end`: System initialization and termination
- `app start/end`: Application/process start and end
- `cpu process, cycles`: CPU processing time in cycles
- `dev in/out, device, cycles`: Input/output operations
- `mem allocate, size, offset`: Memory allocation request
- `mem access, size, offset`: Memory access operation

## Building the Project

### Prerequisites
- GCC compiler
- POSIX-compliant system (Linux, macOS, or Windows with corresponding tools)
- pthread library for thread support

### Compilation

```bash
gcc -o sim04_mf OS_simdriver.c configops.c metadataops.c simulator.c simtimer.c stringUtils.c -lpthread -lm
```

Or use a Makefile if available (create one for easier building).

## Usage

### Basic Command Syntax
```bash
./sim04_mf [config_file] [options]
```

### Command-Line Options
- `-c` or `-cnf`: Display loaded configuration data
- `-m` or `-mdf`: Display loaded metadata
- `-s` or `-sim`: Run the simulator (default if no flags specified)

### Examples

**Run simulator with default settings:**
```bash
./sim04_mf config0.cnf -s
```

**Display configuration and metadata only:**
```bash
./sim04_mf config0.cnf -c -m
```

**Display all information and run simulation:**
```bash
./sim04_mf config0.cnf -c -m -s
```

## Output and Logging

The simulator generates detailed logs of process execution, including:
- Process state transitions
- CPU allocation and execution timing
- I/O operation start/completion
- Memory allocation and access events
- Interrupt handling
- Process completion

### Log Output Example
```
0.00 microseconds: OS: Starting process with PID 0
0.10 microseconds: Process 0: CPU process operation start
10.10 microseconds: Process 0: CPU process operation end
10.20 microseconds: Process 0: I/O input operation start
30.20 microseconds: Process 0: I/O input operation end
```

## Key Algorithms

### FCFS (First Come First Served)
- Non-preemptive: Processes run to completion
- Preemptive: Processes can be interrupted for I/O
- Simplest scheduling approach

### SJF (Shortest Job First)
- Selects process with smallest remaining time
- Minimizes average waiting time
- Can be non-preemptive or preemptive (SRTF)

### Round Robin (RR)
- Preemptive scheduling with time quantum
- Each process gets fixed time slice before yielding CPU
- Good for interactive systems

## Technical Highlights

- **Thread Management**: I/O operations run asynchronously in separate threads
- **Interrupt Handling**: Interrupt queue manages I/O completion events
- **Memory Tracking**: Linked list of memory allocations with PID mapping
- **Modular Design**: Separated concerns for config, metadata, simulation, and utilities
- **Robust Error Handling**: Validation of configuration and metadata files

## Example Use Cases

1. **Educational**: Learn OS concepts through working simulator
2. **Algorithm Comparison**: Evaluate different scheduling algorithms
3. **Performance Analysis**: Analyze impact of scheduling choices
4. **Prototype Testing**: Test scheduling algorithms before OS implementation

## Notes for Future Enhancement

- Support for additional scheduling algorithms
- GUI visualization of process states and scheduling
- More sophisticated memory management (paging, virtual memory)
- Deadlock detection and prevention
- More detailed performance metrics and analysis

## Author Notes

This simulator demonstrates fundamental OS concepts including:
- Process lifecycle and state management
- Context switching and scheduling decisions
- Resource allocation and contention
- Concurrent operation through threading
- Event-driven I/O handling

The code is structured for clarity and extensibility, making it suitable for both educational and experimental purposes.

---
