#include "scheduling.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

void printTrace(const vector<Process> &processes,
                const Timeline &timeline,
                int endTime,
                string title)
{

    cout << left << setw(6) << title;

    for (int t = 0; t <= endTime; t++)
    {
        cout << t % 10 << " ";
    }
    cout << "\n";

    cout << string(48, '-') << "\n";

    for (size_t i = 0; i < processes.size(); i++)
    {

        cout << processes[i].name;

        // align process names
        cout << string(6 - processes[i].name.length(), ' ');

        int executed = 0;

        for (int t = 0; t < endTime; t++)
        {

            char symbol = ' ';

            if (timeline[t] == static_cast<int>(i))
            {
                symbol = '*';
                executed++;
            }
            else if (t >= processes[i].arrivalTime &&
                     (title == "Aging" ||
                      executed < processes[i].serviceTime))
            {
                symbol = '.';
            }

            cout << "|" << symbol;
        }

        cout << "| \n";
    }

    cout << string(48, '-') << "\n\n";
}

void printStats(const vector<Process> &processes,
                const Timeline &timeline,
                string title)
{

    int n = processes.size();

    vector<int> finish(n);
    vector<int> turnaround(n);
    vector<double> normTurn(n);
    // calculate finish time from the timeline
    for (int t = 0; t < (int)timeline.size(); t++)
    {
        if (timeline[t] != -1)
        {
            finish[timeline[t]] = t + 1;
        }
    }

    double totalTurnaround = 0;
    double totalNormTurn = 0;

    for (int i = 0; i < n; i++)
    {
        turnaround[i] = finish[i] - processes[i].arrivalTime;
        normTurn[i] = (double)turnaround[i] / processes[i].serviceTime;

        totalTurnaround += turnaround[i];
        totalNormTurn += normTurn[i];
    }

    // print table
    auto printCell = [](string value)
    {
        int spaces = 5 - value.length();
        int left = spaces / 2;
        int right = spaces - left;

        cout << string(left, ' ') << value
             << string(right, ' ') << "|";
    };

    cout << title << "\n";

    cout << "Process    |";
    for (int i = 0; i < n; i++)
    {
        printCell(processes[i].name);
    }
    cout << "\n";

    cout << "Arrival    |";
    for (int i = 0; i < n; i++)
    {
        printCell(to_string(processes[i].arrivalTime));
    }
    cout << "\n";

    cout << "Service    |";
    for (int i = 0; i < n; i++)
    {
        printCell(to_string(processes[i].serviceTime));
    }
    cout << " Mean|\n";

    cout << "Finish     |";
    for (int i = 0; i < n; i++)
    {
        printCell(to_string(finish[i]));
    }
    cout << "-----|\n";

    cout << "Turnaround |";
    for (int i = 0; i < n; i++)
    {
        printCell(to_string(turnaround[i]));
    }
    cout << setw(5) << fixed << setprecision(2)
         << totalTurnaround / n << "|\n";

    cout << "NormTurn   |";
    for (int i = 0; i < n; i++)
    {
        cout << " " << fixed << setprecision(2) << normTurn[i] << "|";
    }
    cout << " " << fixed << setprecision(2)
         << totalNormTurn / n << "|\n\n";
}

int main()
{

    string mode;
    string policyLine;

    int endTime;
    int numberOfProcesses;

    // read output mode
    cin >> mode;

    // read scheduling policies
    cin >> policyLine;

    // read simulation end time
    cin >> endTime;

    // read num of processes
    cin >> numberOfProcesses;
    vector<Process> processes;

    // ignore remaining newline
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < numberOfProcesses; i++)
    {

        Process p;
        string line;
        stringstream ss;

        getline(cin, line);

        ss.str(line);

        // read process name
        getline(ss, p.name, ',');

        // read arrival time
        ss >> p.arrivalTime;
        ss.ignore(1, ',');

        // read third process value
        int processValue;
        ss >> processValue;

        // store it in both fields.
        // each scheduling algorithm uses the field it needs.
        p.serviceTime = processValue;
        p.priority = processValue;

        processes.push_back(p);
    }
    // split policy line using commas
    stringstream policyStream(policyLine);
    string policyToken;

    while (getline(policyStream, policyToken, ','))
    {

        int policy = stoi(policyToken);
        int quantum = 0;

        // read quantum if a parameter
        if (policyToken.find('-') != string::npos)
        {
            quantum = stoi(
                policyToken.substr(policyToken.find('-') + 1));
        }

        if (policy == 1)
        {
            Timeline result = FCFS(processes, endTime);

            if (mode == "trace")
                printTrace(processes, result, endTime, "FCFS");
            else
                printStats(processes, result, "FCFS");
        }

        else if (policy == 2)
        {
            Timeline result = RR(processes, quantum, endTime);

            if (mode == "trace")
                printTrace(processes, result, endTime,
                           "RR-" + to_string(quantum));
            else
                printStats(processes, result,
                           "RR-" + to_string(quantum));
        }

        else if (policy == 3)
        {
            Timeline result = SPN(processes, endTime);

            if (mode == "trace")
                printTrace(processes, result, endTime, "SPN");
            else
                printStats(processes, result, "SPN");
        }

        else if (policy == 4)
        {

            Timeline result = SRT(processes, endTime);
            if (mode == "trace")
                printTrace(processes, result, endTime, "SRT");
            else
                printStats(processes, result, "SRT");
        }

        else if (policy == 5)
        {
            Timeline result = HRRN(processes, endTime);

            if (mode == "trace")
                printTrace(processes, result, endTime, "HRRN");
            else
                printStats(processes, result, "HRRN");
        }
        else if (policy == 6)
        {
            Timeline result = FB1(processes, endTime);

            if (mode == "trace")
                printTrace(processes, result, endTime, "FB-1");
            else
                printStats(processes, result, "FB-1");
        }
        else if (policy == 7)
        {
            Timeline result = FB2i(processes, endTime);

            if (mode == "trace")
                printTrace(processes, result, endTime, "FB-2i");
            else
                printStats(processes, result, "FB-2i");
        }

        else if (policy == 8)
        {
            Timeline result = Aging(processes, quantum, endTime);

            if (mode == "trace")
                printTrace(processes, result, endTime, "Aging");
            else
                printStats(processes, result, "Aging");
        }
    }

    return 0;
}
