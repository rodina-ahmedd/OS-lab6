#include "scheduling.h"
#include <algorithm>
#include <cstddef>
#include <queue>

Timeline FCFS(const vector<Process>& processes, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);

    //create a list to store process indices
    vector<size_t> order;

    //create a list of process indices
    for (size_t i = 0; i < processes.size(); i++){
        order.push_back(i);
    }

    //sort processes according to arrival time
    for (size_t i = 0; i < order.size(); i++){
        for (size_t j = i + 1; j < order.size(); j++){

            //swap processes if the current process arrives later
            if (processes[order[i]].arrivalTime >
                processes[order[j]].arrivalTime){

                swap(order[i], order[j]);
            }
        }
    }

    //start the simulation from time 0
    int currentTime = 0;

    //execute processes in arrival order
    for (size_t i = 0; i < order.size(); i++){

        //get the index of next process
        int index = order[i];

        //wait until process arrives
        if (currentTime < processes[index].arrivalTime){
            currentTime = processes[index].arrivalTime;
        }

        //calculate finish time of the current process
        int finishTime = currentTime + processes[index].serviceTime;

        //execute the process until it finishes or the simulation ends
        while (currentTime < finishTime && currentTime < endTime){
            timeline[currentTime] = index;
            currentTime++;
        }
    }

    //return the completed timeline
    return timeline;
}

Timeline RR(const vector<Process>& processes, int quantum, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);

    //get number of processes
    int n = processes.size();

    //store the remaining service time for each process
    vector<int> remaining(n);

    //initially remaining time is equal to service time
    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    //create a queue to store processes waiting for the cpu
    queue<int> readyQueue;

    //initialize the simulation variables
    int currentTime = 0;
    int nextProcess = 0;
    int currentProcess = -1;
    int quantumUsed = 0;

    //continue until we reach the simulation end time
    while (currentTime < endTime){

        //add newly arrived processes to the ready queue
        while (nextProcess < n &&
               processes[nextProcess].arrivalTime <= currentTime){
            readyQueue.push(nextProcess);
            nextProcess++;
        }

        //requeue the previous process if its quantum expired
        if (currentProcess != -1 &&
            remaining[currentProcess] > 0 &&
            quantumUsed == quantum){

            readyQueue.push(currentProcess);
            currentProcess = -1;
            quantumUsed = 0;
        }

        //select the next process from the ready queue if the cpu is free
        if (currentProcess == -1 && !readyQueue.empty()){
            currentProcess = readyQueue.front();
            readyQueue.pop();
            quantumUsed = 0;
        }

        //execute the selected process for one time unit
        if (currentProcess != -1){

            //record the running process in the timeline
            timeline[currentTime] = currentProcess;

            //update the remaining service time and quantum usage
            remaining[currentProcess]--;
            quantumUsed++;

            //process finished
            if (remaining[currentProcess] == 0){
                currentProcess = -1;
                quantumUsed = 0;
            }
        }

        //move to the next time unit
        currentTime++;
    }

    //return the completed timeline
    return timeline;
}

Timeline SPN(const vector<Process>& processes, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);

    //get number of processes
    int n = processes.size();

    //keep track of completed processes
    vector<bool> completed(n, false);

    //initialize simulation variables
    int currentTime = 0;
    int completedCount = 0;

    //continue until the simulation ends or all processes are completed
    while (currentTime < endTime && completedCount < n){

        //no process is selected at the beginning of each selection
        int shortestProcess = -1;

        //find shortest available process
        for (int i = 0; i < n; i++){

            //check if the process has arrived and is not completed
            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime){

                //select the first available process or the one with shorter service time
                if (shortestProcess == -1 ||
                    processes[i].serviceTime <
                    processes[shortestProcess].serviceTime){

                    shortestProcess = i;
                }
            }
        }

        //if no process is ready, the cpu stays idle
        if (shortestProcess == -1){
            currentTime++;
            continue;
        }

        //calculate the finish time of the selected process
        int finishTime = currentTime + processes[shortestProcess].serviceTime;

        //execute the selected process until it finishes or the simulation ends
        while (currentTime < finishTime && currentTime < endTime){
            timeline[currentTime] = shortestProcess;
            currentTime++;
        }

        //mark the selected process as completed
        completed[shortestProcess] = true;
        completedCount++;
    }

    //return the completed timeline
    return timeline;
}

Timeline HRRN(const vector<Process>& processes, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);

    //get the number of processes
    int n = processes.size();

    //keep track of completed processes
    vector<bool> completed(n, false);

    //initialize the simulation variables
    int currentTime = 0;
    int completedCount = 0;

    //continue until the simulation ends or all processes are completed
    while (currentTime < endTime && completedCount < n){

        //initialize the selected process and highest response ratio
        int selectedProcess = -1;
        double highestRatio = -1;

        //find the process with the highest response ratio
        for (int i = 0; i < n; i++){

            //check if the process has arrived and is not completed
            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime){

                //calculate the waiting time of the process
                int waitingTime =
                    currentTime - processes[i].arrivalTime;

                //calculate the response ratio
                double responseRatio =
                    (double)(waitingTime + processes[i].serviceTime)
                    / processes[i].serviceTime;

                //select the process with the highest response ratio
                if (responseRatio > highestRatio){
                    highestRatio = responseRatio;
                    selectedProcess = i;
                }
            }
        }

        //if no process is ready, the cpu stays idle
        if (selectedProcess == -1){
            currentTime++;
            continue;
        }

        //calculate the finish time of the selected process
        int finishTime =
            currentTime + processes[selectedProcess].serviceTime;

        //execute selected process until completion or simulation ends
        while (currentTime < finishTime && currentTime < endTime){
            timeline[currentTime] = selectedProcess;
            currentTime++;
        }

        //mark the selected process as completed
        completed[selectedProcess] = true;
        completedCount++;
    }

    //return the completed timeline
    return timeline;
}


Timeline SRT(const vector<Process>& processes, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);

    //get the number of processes
    int n = processes.size();

    //store the remaining service time for each process
    vector<int> remaining(n);

    //initially remaining time is equal to service time
    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    //start the simulation from time 0
    int currentTime = 0;

    //continue until we reach the simulation end time
    while (currentTime < endTime){

        //no process is selected at the beginning of each time unit
        int selectedProcess = -1;

        //check all processes to find the one with the shortest remaining time
        for (int i = 0; i < n; i++){

            //a process must have arrived and must not be finished
            if (processes[i].arrivalTime <= currentTime &&
                remaining[i] > 0){

                //select the first available process or the one with less remaining time
                if (selectedProcess == -1 ||
                    remaining[i] < remaining[selectedProcess]){

                    selectedProcess = i;
                }
            }
        }

        //if no process is ready the cpu stays idle
        if (selectedProcess == -1){
            currentTime++;
            continue;
        }

        //record the selected process in the timeline
        timeline[currentTime] = selectedProcess;

        //execute the process for one time unit
        remaining[selectedProcess]--;

        //move to the next time unit
        currentTime++;
    }

    //return the completed timeline
    return timeline;
}


Timeline FB1(const vector<Process>& processes, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);

    int n = processes.size();

    //store the remaining service time for each process
    vector<int> remaining(n);

    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    //create the feedback queues where lower queue numbers have higher priority
    vector<queue<int>> queues(endTime + 1);

    int nextArrival = 0;

    //store the process currently using the cpu
    int currentProcess = -1;
    int currentQueue = 0;

    for (int currentTime = 0; currentTime < endTime; currentTime++){

        //add all processes that have arrived to the highest priority queue
        while (nextArrival < n &&
               processes[nextArrival].arrivalTime <= currentTime){

            if (remaining[nextArrival] > 0){
                queues[0].push(nextArrival);
            }

            nextArrival++;
        }

        //check if there is another process waiting in any queue
        bool anotherProcessWaiting = false;

        for (int q = 0; q < (int)queues.size(); q++){
            if (!queues[q].empty()){
                anotherProcessWaiting = true;
                break;
            }
        }

        //if another process is waiting, move the current process to the next queue
        if (currentProcess != -1 && anotherProcessWaiting){

            // move the current process one level down
            queues[currentQueue + 1].push(currentProcess);

            currentProcess = -1;
        }

        //if the cpu is free select a process from the highest priority non-empty queue
        if (currentProcess == -1){

            for (int q = 0; q < (int)queues.size(); q++){

                if (!queues[q].empty()){

                    currentProcess = queues[q].front();
                    queues[q].pop();

                    currentQueue = q;

                    break;
                }
            }
        }

        //if no process is ready the cpu stays idle
        if (currentProcess == -1){
            continue;
        }

        //execute the selected process for one time unit
        timeline[currentTime] = currentProcess;
        remaining[currentProcess]--;

        //if the process finishes release the cpu
        if (remaining[currentProcess] == 0){
            currentProcess = -1;
        }
    }

    return timeline;
}


Timeline FB2i(const vector<Process>& processes, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);

    int n = processes.size();

    //store the remaining service time for each process
    vector<int> remaining(n);

    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    //create the feedback queues where lower queue numbers have higher priority
    vector<queue<int>> queues(endTime + 1);

    int nextArrival = 0;

    int currentProcess = -1;
    int currentQueue = 0;

    //count how many time units the current process has used in its queue
    int timeInQueue = 0;

    for (int currentTime = 0; currentTime < endTime; currentTime++){

        //add newly arrived processes to the highest priority queue
        while (nextArrival < n &&
               processes[nextArrival].arrivalTime <= currentTime){

            if (remaining[nextArrival] > 0){
                queues[0].push(nextArrival);
            }

            nextArrival++;
        }

        //check if another process is waiting in any queue
        bool anotherProcessWaiting = false;

        for (int q = 0; q < (int)queues.size(); q++){
            if (!queues[q].empty()){
                anotherProcessWaiting = true;
                break;
            }
        }

        //calculate the quantum of the current queue using 2^currentQueue
        int quantum = 1;

        for (int i = 0; i < currentQueue; i++){
            quantum *= 2;
        }

        //if the quantum expires and another process is waiting, move the current process down
        if (currentProcess != -1 &&
            timeInQueue >= quantum &&
            anotherProcessWaiting){

            //move the process to the next lower priority queue
            queues[currentQueue + 1].push(currentProcess);

            //release the cpu and reset the time used in the queue
            currentProcess = -1;
            timeInQueue = 0;
        }

        //if the cpu is free select a process from the highest priority non-empty queue
        if (currentProcess == -1){

            for (int q = 0; q < (int)queues.size(); q++){

                if (!queues[q].empty()){

                    currentProcess = queues[q].front();
                    queues[q].pop();

                    currentQueue = q;
                    timeInQueue = 0;

                    break;
                }
            }
        }

        //if no process is ready, the cpu stays idle
        if (currentProcess == -1){
            continue;
        }

        //execute the selected process for one time unit
        timeline[currentTime] = currentProcess;

        remaining[currentProcess]--;
        timeInQueue++;

        //if the process finishes release the cpu and reset the queue time
        if (remaining[currentProcess] == 0){
            currentProcess = -1;
            timeInQueue = 0;
        }
    }

    return timeline;
}


Timeline Aging(const vector<Process>& processes, int quantum, int endTime){

    //create a timeline and initialize all time slots as idle
    Timeline timeline(endTime, -1);
    int n = processes.size();

    //store the current priority of each process
    vector<int> priority(n);

    for (int i = 0; i < n; i++){
        priority[i] = processes[i].priority;
    }

    //store the processes waiting for the cpu
    vector<int> ready;

    int nextArrival = 0;
    int currentProcess = -1;
    int currentTime = 0;

    while (currentTime < endTime){

        //add all newly arrived processes to the ready list
        while (nextArrival < n &&
               processes[nextArrival].arrivalTime <= currentTime){

            ready.push_back(nextArrival);
            nextArrival++;
        }

        //reset the current process priority to its initial priority
        if (currentProcess != -1){
            priority[currentProcess] = processes[currentProcess].priority;
        }

        //increase the priority of all waiting processes by one
        for (int i = 0; i < (int)ready.size(); i++){
            priority[ready[i]]++;
        }

        //find the waiting process with the highest priority
        int selectedProcess = -1;
        int selectedPosition = -1;

        for (int i = 0; i < (int)ready.size(); i++){

            int p = ready[i];

            if (selectedProcess == -1 ||
                priority[p] > priority[selectedProcess]){

                selectedProcess = p;
                selectedPosition = i;
            }
        }

        //keep the current process if its priority is higher than the waiting processes
        //if priorities are equal then the waiting process gets the cpu turn (round robin)
        if (currentProcess != -1 &&
            (selectedProcess == -1 ||
             priority[currentProcess] > priority[selectedProcess])){

            selectedProcess = currentProcess;
            selectedPosition = -1;
        }

        //if no process is ready, move to the next time unit
        if (selectedProcess == -1){
            currentTime++;
            continue;
        }

        //if a different process is selected switch the running process
        if (selectedProcess != currentProcess){

            //return the previous process to the ready list
            if (currentProcess != -1){
                ready.push_back(currentProcess);
            }

            //remove the selected process from the ready list
            ready.erase(ready.begin() + selectedPosition);

            currentProcess = selectedProcess;
        }

        //run the selected process for the given quantum
        int timeToRun = quantum;

        if (timeToRun <= 0){
            timeToRun = 1;
        }

        while (timeToRun > 0 && currentTime < endTime){

            timeline[currentTime] = currentProcess;

            currentTime++;
            timeToRun--;

            //add any processes that arrive while the current process is running
            while (nextArrival < n &&
                   processes[nextArrival].arrivalTime <= currentTime){

                ready.push_back(nextArrival);
                nextArrival++;
            }
        }
    }

    return timeline;
}