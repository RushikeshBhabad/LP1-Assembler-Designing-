#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include<bits/stdc++.h>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority = 0;
    int start = -1;
    int completion = 0;
    int remaining = 0;
};

void displayResults(const string &title, vector<Process> &processes) {
    int n = processes.size();
    float avgTAT = 0, avgWT = 0;

    cout << "\n" << title << endl;
    cout << "PID\tArrival\tBurst\tStart\tComplete\tTurnAround\tWaiting\n";

    for (auto &p : processes) {
        int tat = p.completion - p.arrival;
        int wt = tat - p.burst;
        avgTAT += tat;
        avgWT += wt;

        cout << p.pid << "\t" << p.arrival << "\t\t" << p.burst << "\t\t"
             << p.start << "\t\t" << p.completion << "\t\t"
             << tat << "\t\t" << wt << endl;
    }

    cout << "\nAverage Turnaround Time: " << avgTAT / n
         << "\nAverage Waiting Time: " << avgWT / n << endl;
}

void firstComeFirstServeAlgorithm(vector<Process> processes) {
    sort(processes.begin(), processes.end(), [](auto &a, auto &b) {
        return a.arrival < b.arrival;
    });

    int time = 0;
    for (auto &p : processes) {
        if (time < p.arrival) time = p.arrival;
        p.start = time;
        time += p.burst;
        p.completion = time;
    }

    displayResults("First Come First Serve (FCFS)", processes);
}

void shortestJobFirstPreemptive(vector<Process> processes) {
    int n = processes.size();
    for (auto &p : processes) p.remaining = p.burst;

    int time = 0, completed = 0;

    while (completed < n) {
        int idx = -1;
        int minRemain = 1e9;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= time && processes[i].remaining > 0) {
                if (processes[i].remaining < minRemain) {
                    minRemain = processes[i].remaining;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        if (processes[idx].start == -1) processes[idx].start = time;

        processes[idx].remaining--;
        time++;

        if (processes[idx].remaining == 0) {
            processes[idx].completion = time;
            completed++;
        }
    }

    displayResults("Shortest Job First (Preemptive)", processes);
}

void roundRobin(vector<Process> &p, int tq) {
    int n = p.size();
    queue<int> q;
    vector<int> done(n, 0);
    int time = 0, completed = 0;

    for (int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
        p[i].start = -1;
        p[i].completion = 0;
    }

    while (completed < n) {
        // 🟢 Add newly arrived processes
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                done[i] = true;
                q.push(i);
            }
        }

        // 🟡 CPU idle → move time forward
        if (q.empty()) {
            time++;
            continue;
        }

        int idx = q.front();
        q.pop();
        // inQueue[idx] = 0;                                                                                                                                                                                                            

        // Record first start time
        if (p[idx].start == -1)
            p[idx].start = time;

        int exec = min(tq, p[idx].remaining);
        p[idx].remaining -= exec;
        time += exec;

        // 🟢 Add new arrivals after execution
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                q.push(i);
            }
        }

        // 🟣 Requeue or complete process
        if (p[idx].remaining > 0) {
            q.push(idx);
        
        } else {
            completed++;
            p[idx].completion = time;
        }
    }

    displayResults("Round Robin (Time Quantum = " + to_string(tq) + ")", p);
}


void priorityNonPreemptive(vector<Process> processes) {
    int n = processes.size();
    for (auto &p : processes) p.remaining = p.burst;

    int time = 0, completed = 0;

    while (completed < n) {
        int idx = -1;
        int bestPriority = 1e9;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= time && processes[i].remaining > 0) {
                if (processes[i].priority < bestPriority) {
                    bestPriority = processes[i].priority;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        if (processes[idx].start == -1)
            processes[idx].start = time;

        time += processes[idx].burst;
        processes[idx].completion = time;
        processes[idx].remaining = 0;
        completed++;
    }

    displayResults("Priority Scheduling (Non-Preemptive)", processes);
}

void priorityPreemptive(vector<Process> processes) {
    int n = processes.size();
    for (auto &p : processes) p.remaining = p.burst;

    int time = 0, completed = 0;

    while (completed < n) {
        int highestPriority = 1e9;
        int idx = -1;

        // Find the process with the highest priority among available ones
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= time && processes[i].remaining > 0) {
                if (processes[i].priority < highestPriority) {
                    highestPriority = processes[i].priority;
                    idx = i;
                }
            }
        }

        if (idx == -1) { // no process available at this time
            time++;
            continue;
        }

        if (processes[idx].start == -1)
            processes[idx].start = time;

        // Execute one time unit (preemptive)
        processes[idx].remaining--;
        time++;

        if (processes[idx].remaining == 0) {
            processes[idx].completion = time;
            completed++;
        }
    }

    displayResults("Priority Scheduling (Preemptive)", processes);
}


int main() {
        vector<Process> processes = {
        {1, 0, 5, 2},   // arrives first
        {2, 1, 4, 1},   // arrives second, highest priority
        {3, 2, 2, 3},   // medium priority
        {4, 4, 1, 2}    // same priority as P1, arrives later
    };

    firstComeFirstServeAlgorithm(processes);
    shortestJobFirstPreemptive(processes);
    vector<Process> rr = processes;  // fresh copy
    roundRobin(rr, 20);
    priorityNonPreemptive(processes);
    priorityPreemptive(processes);

    return 0;
}