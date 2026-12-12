#include "scheduling.h"
#include <algorithm>
#include <cstddef>
#include <queue>

Timeline FCFS(const vector<Process>& processes, int endTime){

    Timeline timeline(endTime, -1);

    vector<size_t> order;

    // Create a list of process indices
    for (size_t i = 0; i < processes.size(); i++){
        order.push_back(i);
    }

    // Sort according to arrival time
    for (size_t i = 0; i < order.size(); i++){
        for (size_t j = i + 1; j < order.size(); j++){

            if (processes[order[i]].arrivalTime >
                processes[order[j]].arrivalTime){

                swap(order[i], order[j]);
            }
        }
    }

    int currentTime = 0;

    // Execute processes in arrival order
    for (size_t i = 0; i < order.size(); i++){

        int index = order[i];

        if (currentTime < processes[index].arrivalTime){
            currentTime = processes[index].arrivalTime;
        }

        int finishTime = currentTime + processes[index].serviceTime;

        while (currentTime < finishTime && currentTime < endTime){
            timeline[currentTime] = index;
            currentTime++;
        }
    }

    return timeline;
}

Timeline RR(const vector<Process>& processes, int quantum, int endTime){

    Timeline timeline(endTime, -1);

    int n = processes.size();

    vector<int> remaining(n);

    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    queue<int> readyQueue;

    int currentTime = 0;
    int nextProcess = 0;
    int currentProcess = -1;
    int quantumUsed = 0;

    while (currentTime < endTime){

        // Add newly arrived processes
        while (nextProcess < n &&
               processes[nextProcess].arrivalTime <= currentTime){
            readyQueue.push(nextProcess);
            nextProcess++;
        }

        // Requeue the previous process if its quantum expired
        if (currentProcess != -1 &&
            remaining[currentProcess] > 0 &&
            quantumUsed == quantum){

            readyQueue.push(currentProcess);
            currentProcess = -1;
            quantumUsed = 0;
        }

        // Select next process
        if (currentProcess == -1 && !readyQueue.empty()){
            currentProcess = readyQueue.front();
            readyQueue.pop();
            quantumUsed = 0;
        }

        // Execute one time unit
        if (currentProcess != -1){

            timeline[currentTime] = currentProcess;

            remaining[currentProcess]--;
            quantumUsed++;

            // Process finished
            if (remaining[currentProcess] == 0){
                currentProcess = -1;
                quantumUsed = 0;
            }
        }

        currentTime++;
    }

    return timeline;
}

Timeline SPN(const vector<Process>& processes, int endTime){

    Timeline timeline(endTime, -1);

    int n = processes.size();

    vector<bool> completed(n, false);

    int currentTime = 0;
    int completedCount = 0;

    while (currentTime < endTime && completedCount < n){

        int shortestProcess = -1;

        // Find the shortest available process
        for (int i = 0; i < n; i++){

            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime){

                if (shortestProcess == -1 ||
                    processes[i].serviceTime <
                    processes[shortestProcess].serviceTime){

                    shortestProcess = i;
                }
            }
        }

        // If no process is ready, CPU stays idle
        if (shortestProcess == -1){
            currentTime++;
            continue;
        }

        // Execute the selected process until it finishes
        int finishTime = currentTime + processes[shortestProcess].serviceTime;

        while (currentTime < finishTime && currentTime < endTime){
            timeline[currentTime] = shortestProcess;
            currentTime++;
        }

        completed[shortestProcess] = true;
        completedCount++;
    }

    return timeline;
}

Timeline HRRN(const vector<Process>& processes, int endTime){

    Timeline timeline(endTime, -1);

    int n = processes.size();

    vector<bool> completed(n, false);

    int currentTime = 0;
    int completedCount = 0;

    while (currentTime < endTime && completedCount < n){

        int selectedProcess = -1;
        double highestRatio = -1;

        // Find the process with the highest response ratio
        for (int i = 0; i < n; i++){

            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime){

                int waitingTime =
                    currentTime - processes[i].arrivalTime;

                double responseRatio =
                    (double)(waitingTime + processes[i].serviceTime)
                    / processes[i].serviceTime;

                if (responseRatio > highestRatio){
                    highestRatio = responseRatio;
                    selectedProcess = i;
                }
            }
        }

        // If no process is ready, CPU stays idle
        if (selectedProcess == -1){
            currentTime++;
            continue;
        }

        // Execute selected process until completion
        int finishTime =
            currentTime + processes[selectedProcess].serviceTime;

        while (currentTime < finishTime && currentTime < endTime){
            timeline[currentTime] = selectedProcess;
            currentTime++;
        }

        completed[selectedProcess] = true;
        completedCount++;
    }

    return timeline;
}