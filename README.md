# CC373 - Operating Systems Lab 6
## CPU Scheduling Policies

### Description
This program simulates and visualizes CPU scheduling algorithms.

The implemented algorithms are:
1. FCFS (First Come First Serve)
2. RR (Round Robin)
3. SPN (Shortest Process Next)
4. HRRN (Highest Response Ratio Next)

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

This generates an executable file named `lab6`.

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
2. Scheduling policy number and its parameter, if required.
3. Simulation end time.
4. Number of processes.
5. Process information (name, arrival time, service time).

For Round Robin, specify the quantum using the format `2-q`, for example `2-4`.

### Output
- `trace`: Displays the execution timeline of each process.
- `stats`: Displays scheduling statistics, including finish time, turnaround time, and normalized turnaround time.