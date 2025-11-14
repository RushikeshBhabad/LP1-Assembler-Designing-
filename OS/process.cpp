#include<iostream>
#include<limits.h>
#include<queue>
#include<vector>
#include<algorithm>
using namespace std;

class schedule {
public:
    int id, at, bt, tat = 0, ct = 0, wt = 0, priority = 0;
    schedule(int id, int bt, int at) {
        this->id = id;
        this->bt = bt;
        this->at = at;
    }
};

struct runningQ {
    int starttime;
    int processId;
    int completionTime;
};

bool comparevyID(const schedule& t1, const schedule& t2) {
    return t1.id < t2.id;
}

bool comparevyAT(const schedule& t1, const schedule& t2) {
    return t1.at < t2.at;
}

void displayGanttChart(vector<runningQ>& runChart) {
    cout << "Gantt Chart:\n";
    for (auto& r : runChart) {
        cout << "| P" << r.processId << " (" << r.starttime << "-" << r.completionTime << ") ";
    }
    cout << "|\n";
}

void displayTable(vector<schedule>& Q, int n) {
    float avgTAT = 0, avgWT = 0;
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\tPRIORITY\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << Q[i].id << "\t" << Q[i].at << "\t" << Q[i].bt << "\t" << Q[i].ct << "\t" << Q[i].tat << "\t" << Q[i].wt << "\t" << Q[i].priority << "\n";
        avgTAT += Q[i].tat;
        avgWT += Q[i].wt;
    }
    cout << "\nAverage TAT: " << (avgTAT / n);
    cout << "\nAverage WT : " << (avgWT / n) << endl;
}

void fcfs(vector<schedule> Q, int n) {
    sort(Q.begin(), Q.end(), comparevyAT);
    int currentTime = 0;
    vector<runningQ> runChart;
    for (int i = 0; i < n; i++) {
        if (currentTime < Q[i].at)
            currentTime = Q[i].at;
        runningQ r;
        r.starttime = currentTime;
        currentTime += Q[i].bt;
        Q[i].ct = currentTime;
        Q[i].tat = Q[i].ct - Q[i].at;
        Q[i].wt = Q[i].tat - Q[i].bt;
        r.completionTime = Q[i].ct;
        r.processId = Q[i].id;
        runChart.push_back(r);
    }
    sort(Q.begin(), Q.end(), comparevyID);
    cout << "\n--- FCFS Scheduling ---\n";
    displayGanttChart(runChart);
    displayTable(Q, n);
}

void sjf_non_premptive(vector<schedule> Q, int n) {
    vector<bool> done(n, false);
    int completed = 0, currentTime = 0;
    vector<schedule> result;
    vector<runningQ> runChart;
    while (completed < n) {
        int idx = -1, min_bt = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && Q[i].at <= currentTime) {
                if (Q[i].bt < min_bt || (Q[i].bt == min_bt && Q[i].at < Q[idx].at)) {
                    min_bt = Q[i].bt;
                    idx = i;
                }
            }
        }
        if (idx == -1) currentTime++;
        else {
            runningQ r;
            r.starttime = currentTime;
            Q[idx].ct = currentTime + Q[idx].bt;
            r.completionTime = Q[idx].ct;
            r.processId = Q[idx].id;
            Q[idx].tat = Q[idx].ct - Q[idx].at;
            Q[idx].wt = Q[idx].tat - Q[idx].bt;
            currentTime = Q[idx].ct;
            done[idx] = true;
            result.push_back(Q[idx]);
            runChart.push_back(r);
            completed++;
        }
    }
    sort(result.begin(), result.end(), comparevyID);
    cout << "\n--- SJF Non-Preemptive Scheduling ---\n";
    displayGanttChart(runChart);
    displayTable(result, n);
}

void sjf_preemptive(vector<schedule> Q, int n) {
    vector<int> remainingTime(n);
    for (int i = 0; i < n; i++) remainingTime[i] = Q[i].bt;
    int completed = 0, currentTime = 0, last = -1;
    vector<runningQ> runChart;
    while (completed != n) {
        int idx = -1, min_bt = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (Q[i].at <= currentTime && remainingTime[i] > 0) {
                if (remainingTime[i] < min_bt) {
                    min_bt = remainingTime[i];
                    idx = i;
                }
            }
        }
        if (idx == -1) {
            currentTime++;
            continue;
        }
        if (last != idx) {
            runningQ r;
            r.starttime = currentTime;
            r.processId = Q[idx].id;
            runChart.push_back(r);
            last = idx;
        }
        currentTime++;
        remainingTime[idx]--;
        if (remainingTime[idx] == 0) {
            Q[idx].ct = currentTime;
            Q[idx].tat = Q[idx].ct - Q[idx].at;
            Q[idx].wt = Q[idx].tat - Q[idx].bt;
            runChart.back().completionTime = currentTime;
            completed++;
        } else {
            runChart.back().completionTime = currentTime;
        }
    }
    sort(Q.begin(), Q.end(), comparevyID);
    cout << "\n--- SJF Preemptive Scheduling ---\n";
    displayGanttChart(runChart);
    displayTable(Q, n);
}

void roundrobin(vector<schedule> Q, int n) {
    vector<int> remainingTime(n);
    int timeQuantum;
    cout << "\nEnter time Quantum: ";
    cin >> timeQuantum;
    for (int i = 0; i < n; i++) remainingTime[i] = Q[i].bt;
    queue<runningQ> RunQ;
    queue<int> readyQ;
    int currenttime = 0, executiontime = 0, nextProcessidx = 0, completedProcess = 0;
    sort(Q.begin(), Q.end(), comparevyAT);
    while (nextProcessidx < n && Q[nextProcessidx].at <= currenttime) {
        readyQ.push(nextProcessidx);
        nextProcessidx++;
    }
    while (!readyQ.empty()) {
        int idx = readyQ.front(); readyQ.pop();
        executiontime = min(remainingTime[idx], timeQuantum);
        runningQ r;
        r.starttime = currenttime;
        r.processId = Q[idx].id;
        currenttime += executiontime;
        r.completionTime = currenttime;
        RunQ.push(r);
        remainingTime[idx] -= executiontime;
        if (remainingTime[idx] == 0) {
            Q[idx].ct = currenttime;
            Q[idx].tat = Q[idx].ct - Q[idx].at;
            Q[idx].wt = Q[idx].tat - Q[idx].bt;
            completedProcess++;
        }
        while (nextProcessidx < n && Q[nextProcessidx].at <= currenttime) {
            readyQ.push(nextProcessidx);
            nextProcessidx++;
        }
        if (remainingTime[idx] > 0) {
            readyQ.push(idx);
        }
        if (readyQ.empty() && nextProcessidx < n) {
            currenttime = Q[nextProcessidx].at;
            readyQ.push(nextProcessidx);
            nextProcessidx++;
        }
    }
    cout << "\n--- Round Robin Scheduling ---\n";
    queue<runningQ> tempRunQ = RunQ;
    vector<runningQ> runChart;
    // displayGanttChart(vector<runningQ>{tempRunQ.front()});
    while (!tempRunQ.empty()) {
        runChart.push_back(tempRunQ.front());
        tempRunQ.pop();
    }
    displayGanttChart(runChart);
    sort(Q.begin(), Q.end(), comparevyID);
    displayTable(Q, n);
}

void priority(vector<schedule> Q, int n) {
    int currentTime = 0, completed = 0;
    vector<bool> done(n, false);
    vector<schedule> result;
    vector<runningQ> runChart;
    while (completed < n) {
        int idx = -1, min_priority = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && Q[i].at <= currentTime) {
                if (Q[i].priority < min_priority ||
                    (Q[i].priority == min_priority && Q[i].at < Q[idx].at)) {
                    min_priority = Q[i].priority;
                    idx = i;
                }
            }
        }
        if (idx == -1) {
            currentTime++;
        } else {
            runningQ r;
            r.starttime = currentTime;
            Q[idx].ct = currentTime + Q[idx].bt;
            currentTime = Q[idx].ct;
            r.completionTime = Q[idx].ct;
            r.processId = Q[idx].id;
            Q[idx].tat = Q[idx].ct - Q[idx].at;
            Q[idx].wt = Q[idx].tat - Q[idx].bt;
            result.push_back(Q[idx]);
            runChart.push_back(r);
            done[idx] = true;
            completed++;
        }
    }
    sort(result.begin(), result.end(), comparevyID);
    cout << "\n--- Priority Scheduling (Non-Preemptive) ---\n";
    displayGanttChart(runChart);
    displayTable(result, n);
}

int main() {
    vector<schedule> Q;
    cout << "Enter number of processes: ";
    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        int bt, at, pr;
        cout << "Enter burst time, arrival time, and priority for process " << i << ": ";
        cin >> bt >> at >> pr;
        schedule p(i, bt, at);
        p.priority = pr;
        Q.push_back(p);
    }
    int ch;
    cout << "\nChoose Scheduling Algorithm:\n";
    cout << "1. FCFS\n2. SJF Non-Preemptive\n3. SJF Preemptive\n4. Round Robin\n5. Priority Scheduling\nEnter: ";
    cin >> ch;
    if (ch == 1) fcfs(Q, n);
    else if (ch == 2) sjf_non_premptive(Q, n);
    else if (ch == 3) sjf_preemptive(Q, n);
    else if (ch == 4) roundrobin(Q, n);
    else if (ch == 5) priority(Q, n);
    else cout << "Invalid Choice.\n";
    return 0;
}