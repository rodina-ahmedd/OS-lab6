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


Timeline SRT(const vector<Process>& processes, int endTime){

    // timeline nebda2 kol el wa2t idle (-1)
    Timeline timeline(endTime, -1);

    // 3adad el processes
    int n = processes.size();

    // Vector bakhazen fih el remaining time bta3 kol process
    vector<int> remaining(n);

    // Fel awel el remaining time howa nafs el service time
    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    // Benebda2 el simulation mn time 0
    int currentTime = 0;

    // Benefdal nehseb lehad ma newsal lel endTime
    while (currentTime < endTime){

        // assume en mafish process ekhtarnaha lesa
        int selectedProcess = -1;

        // n3dy 3ala kol el processes 3ashan nekhtar the most suitable one
        for (int i = 0; i < n; i++){

            // El process lazm tkoun weslet w lesa makhalsetsh
            if (processes[i].arrivalTime <= currentTime &&
                remaining[i] > 0){

                // law di awel process ready nekhtarha
                // Aw law remaining beta3ha a2al men el process eli ekhtarnaha
                if (selectedProcess == -1 ||
                    remaining[i] < remaining[selectedProcess]){

                    selectedProcess = i;
                }
            }
        }

        // Law mafish ay process ready el CPU hayefdal idle
        if (selectedProcess == -1){
            currentTime++;
            continue;
        }

        // n7ot index bta3 el process eli hateshtaghal fel timeline
        timeline[currentTime] = selectedProcess;

        // el process eshtaghalet one time unit fa bna2as remaining wahed
        remaining[selectedProcess]--;

        // nrouh lel time eli ba3do
        currentTime++;
    }

    // bn-return el timeline ba3d ma el simulation tekhlas
    return timeline;
}


Timeline FB1(const vector<Process>& processes, int endTime){

    // timeline nebda2 kol el wa2t idle (-1)
    Timeline timeline(endTime, -1);

    int n = processes.size();

    // remaining service time le kol process
    vector<int> remaining(n);

    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    // queues bta3et el feedback scheduling
    vector<queue<int>> queues(endTime + 1);

    int nextArrival = 0;

    // el process eli shghala delw2ty
    int currentProcess = -1;
    int currentQueue = 0;

    for (int currentTime = 0; currentTime < endTime; currentTime++){

        // ndkhl el processes eli weslet
        while (nextArrival < n &&
               processes[nextArrival].arrivalTime <= currentTime){

            if (remaining[nextArrival] > 0){
                queues[0].push(nextArrival);
            }

            nextArrival++;
        }

        // nshouf law fe ay process tanya waiting
        bool anotherProcessWaiting = false;

        for (int q = 0; q < (int)queues.size(); q++){
            if (!queues[q].empty()){
                anotherProcessWaiting = true;
                break;
            }
        }

        // law fe process waiting el current process bt-preempt
        if (currentProcess != -1 && anotherProcessWaiting){

            // el process btnzl queue wahda
            queues[currentQueue + 1].push(currentProcess);

            currentProcess = -1;
        }

        // law mafish process shghala nekhtar a3la priority queue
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

        // law mafish process ready el CPU hayefdal idle
        if (currentProcess == -1){
            continue;
        }

        // el process teshtghl one time unit
        timeline[currentTime] = currentProcess;
        remaining[currentProcess]--;

        // law el process khalaset, nfdy el current process
        if (remaining[currentProcess] == 0){
            currentProcess = -1;
        }
    }

    return timeline;
}


Timeline FB2i(const vector<Process>& processes, int endTime){

    Timeline timeline(endTime, -1);

    int n = processes.size();

    // Array betkhzn kam time unit ba2y le kol process 3shan tkhls(service time)
    vector<int> remaining(n);

    for (int i = 0; i < n; i++){
        remaining[i] = processes[i].serviceTime;
    }

    // queues bta3et el feedback scheduling
    vector<queue<int>> queues(endTime + 1);

    int nextArrival = 0;

    int currentProcess = -1;
    int currentQueue = 0;

    // 3adad el time units eli el process shghlhom fel queue
    int timeInQueue = 0;

    for (int currentTime = 0; currentTime < endTime; currentTime++){

        // ndkhl el processes eli weslet Q0(higest priority)
        while (nextArrival < n &&
               processes[nextArrival].arrivalTime <= currentTime){

            if (remaining[nextArrival] > 0){
                queues[0].push(nextArrival);
            }

            nextArrival++;
        }

        // nshouf law fe ay process tanya waiting
        bool anotherProcessWaiting = false;

        for (int q = 0; q < (int)queues.size(); q++){
            if (!queues[q].empty()){
                anotherProcessWaiting = true;
                break;
            }
        }

        // quantum bta3 el queue el haleya = 2^currentQueue
        int quantum = 1;

        for (int i = 0; i < currentQueue; i++){
            quantum *= 2;
        }

        // law el quantum khls w fe process tanya waiting preemption
        if (currentProcess != -1 &&
            timeInQueue >= quantum &&
            anotherProcessWaiting){

            // el process betenzel queue wahda
            queues[currentQueue + 1].push(currentProcess);
            // w bnfdy el current pocess
            currentProcess = -1; 
            timeInQueue = 0;
        }

        // law mafish process shghala nekhtar a3la priority queue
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

        // law mafish process ready el CPU hayefdal idle
        if (currentProcess == -1){
            continue;
        }

        // el process teshtghl one time unit
        timeline[currentTime] = currentProcess;

        remaining[currentProcess]--;
        timeInQueue++;

        // law el process khalaset
        if (remaining[currentProcess] == 0){
            currentProcess = -1;
            timeInQueue = 0;
        }
    }

    return timeline;
}


Timeline Aging(const vector<Process>& processes, int quantum, int endTime){

    Timeline timeline(endTime, -1);
    int n = processes.size();

    // nkhzn el priority el haleya le kol process
    vector<int> priority(n);

    for (int i = 0; i < n; i++){
        priority[i] = processes[i].priority;
    }

    // el processes eli mestaneya tdkhol el CPU
    vector<int> ready;

    int nextArrival = 0;
    int currentProcess = -1;
    int currentTime = 0;

    while (currentTime < endTime){

        // ndkhl el processes eli weslet
        while (nextArrival < n &&
               processes[nextArrival].arrivalTime <= currentTime){

            ready.push_back(nextArrival);
            nextArrival++;
        }

        // nrg3 priority el current process lel initial priority
        if (currentProcess != -1){
            priority[currentProcess] = processes[currentProcess].priority;
        }

        // n3ly priority kol el processes eli fel ready list
        for (int i = 0; i < (int)ready.size(); i++){
            priority[ready[i]]++;
        }

        // ndwr 3ala a3la priority fel ready list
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

        // law current priority a3la yefdal howa
        // law el priority equal el ready process takhod el dor(round robin)
        if (currentProcess != -1 &&
            (selectedProcess == -1 ||
             priority[currentProcess] > priority[selectedProcess])){

            selectedProcess = currentProcess;
            selectedPosition = -1;
        }

        // law mafish ay process ready nestana el arrival eli ba3do
        if (selectedProcess == -1){
            currentTime++;
            continue;
        }

        // law process gdeeda hatestelem el CPU
        if (selectedProcess != currentProcess){

            // Neraga3 el current lel ready list
            if (currentProcess != -1){
                ready.push_back(currentProcess);
            }

            // asheel el process el ekhtarnaha men el ready list
            ready.erase(ready.begin() + selectedPosition);

            currentProcess = selectedProcess;
        }

        // el process takhod el CPU le quantum wahed
        int timeToRun = quantum;

        if (timeToRun <= 0){
            timeToRun = 1;
        }

        while (timeToRun > 0 && currentTime < endTime){

            timeline[currentTime] = currentProcess;

            currentTime++;
            timeToRun--;

            // Ndkhl ay process weslet wa2t el execution
            while (nextArrival < n &&
                   processes[nextArrival].arrivalTime <= currentTime){

                ready.push_back(nextArrival);
                nextArrival++;
            }
        }
    }

    return timeline;
}
