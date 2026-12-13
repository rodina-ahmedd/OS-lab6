# CC373 - Operating Systems Lab 6
## CPU Scheduling Policies

### Description
This program simulates and visualizes eight CPU scheduling algorithms:

1. FCFS (First Come First Serve)
2. RR (Round Robin)
3. SPN (Shortest Process Next)
4. SRT (Shortest Remaining Time)
5. HRRN (Highest Response Ratio Next)
6. FB-1 (Feedback, q = 1)
7. FB-2i (Feedback, q = 2^i)
8. Aging

### Requirements
- Linux operating system
- g++ compiler
- Make utility
- C++17 support

### Compilation
To compile the program, navigate to the project directory and run:

```bash
make
```

This generates an executable named `lab6`.

To remove the executable, run:

```bash
make clean
```

### Running the Program
The program reads its input from standard input.

Run it using input redirection:

```bash
./lab6 < input.txt
```

### Input Format
The input consists of:

1. Output mode: `trace` or `stats`.
2. A comma-separated list of scheduling policies and their parameters, if required.
3. Simulation end time.
4. Number of processes.
5. Process information, with one process per line.

For algorithms 1 through 7, each process is described using:
- Process name
- Arrival time
- Service time

For algorithm 8 (Aging), each process is described using:
- Process name
- Arrival time
- Initial priority

### Scheduling Policy Parameters
Round Robin and Aging require a time quantum.

Examples:
- `2-4`: Round Robin with quantum 4.
- `8-1`: Aging with quantum 1.

Multiple policies can be specified in the second input line, separated by commas.

### Output
The program supports two output modes:

- `trace`: Displays the execution timeline of each process. `*` represents a running process, while `.` represents a process waiting in the ready list.
- `stats`: Displays scheduling statistics, including arrival time, service time, finish time, turnaround time, and normalized turnaround time.