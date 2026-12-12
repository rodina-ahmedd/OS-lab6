#ifndef SCHEDULING_H
#define SCHEDULING_H

#include <string>
#include <vector>

using namespace std;

// Information about each process
struct Process {
    string name;
    int arrivalTime;
    int serviceTime;
    int priority;
};

// Each timeline entry represents the process running at that time.
// -1 means the CPU is idle.
using Timeline = vector<int>;

// Scheduling algorithms
Timeline FCFS(const vector<Process>& processes, int endTime);

Timeline RR(const vector<Process>& processes, int quantum, int endTime);

Timeline SPN(const vector<Process>& processes, int endTime);

Timeline SRT(const vector<Process>& processes, int endTime);

Timeline HRRN(const vector<Process>& processes, int endTime);

Timeline FB1(const vector<Process>& processes, int endTime);

Timeline FB2i(const vector<Process>& processes, int endTime);

Timeline Aging(const vector<Process>& processes, int parameter, int endTime);

#endif