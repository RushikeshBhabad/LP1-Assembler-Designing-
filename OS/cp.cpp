#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

// Structure to store process details
struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival Time
    int burst;      // Burst Time
    int priority;   // Priority (smaller number = higher priority)
    int remaining;  // Remaining time (for preemptive algorithms)
    int waiting;    // Waiting Time
    int turnaround; // Turnaround Time
};



/*--------------------------------------------------------
 🟢 1. FCFS (First Come First Serve) - Non-Preemptive
---------------------------------------------------------*/
void FCFS(vector<Process> p) {
    int n = p.size();
    int currentTime = 0;
    float totalWT = 0, totalTAT = 0;

    // Sort by arrival time
    sort(p.begin(), p.end(), [](Process a, Process b) {
        return a.arrival < b.arrival;
    });

    cout << "\n--- FCFS Scheduling ---\n";

    for (int i = 0; i < n; i++) {
        if (currentTime < p[i].arrival)
            currentTime = p[i].arrival;

        p[i].waiting = currentTime - p[i].arrival;
        currentTime += p[i].burst;
        p[i].turnaround = p[i].waiting + p[i].burst;

        totalWT += p[i].waiting;
        totalTAT += p[i].turnaround;
    }

    cout << "PID\tAT\tBT\tWT\tTAT\n";
    for (auto &x : p)
        cout << x.pid << "\t" << x.arrival << "\t" << x.burst << "\t" << x.waiting << "\t" << x.turnaround << "\n";

    cout << "Average WT = " << totalWT / n << ", Average TAT = " << totalTAT / n << "\n";
}



/*--------------------------------------------------------
 🟡 2. SJF (Shortest Job First) - Non-Preemptive
   → Process with smallest Burst Time runs next.
---------------------------------------------------------*/
void SJF_NonPreemptive(vector<Process> p) {
    int n = p.size();
    int completed = 0, currentTime = 0;
    float totalWT = 0, totalTAT = 0;
    vector<int> done(n, 0);

    cout << "\n--- SJF (Non-Preemptive) Scheduling ---\n";

    while (completed < n) {
        int idx = -1, minBurst = 1e9;

        // Select process with smallest burst among arrived processes
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && !done[i] && p[i].burst < minBurst) {
                minBurst = p[i].burst;
                idx = i;
            }
        }

        // If no process has arrived yet
        if (idx == -1) {
            currentTime++;
            continue;
        }

        done[idx] = 1;
        p[idx].waiting = currentTime - p[idx].arrival;
        currentTime += p[idx].burst;
        p[idx].turnaround = p[idx].waiting + p[idx].burst;

        totalWT += p[idx].waiting;
        totalTAT += p[idx].turnaround;
        completed++;
    }

    cout << "PID\tAT\tBT\tWT\tTAT\n";
    for (auto &x : p)
        cout << x.pid << "\t" << x.arrival << "\t" << x.burst << "\t" << x.waiting << "\t" << x.turnaround << "\n";

    cout << "Average WT = " << totalWT / n << ", Average TAT = " << totalTAT / n << "\n";
}



/*--------------------------------------------------------
 🟠 3. SJF (Preemptive / SRTF)
   → Always run the process with the smallest remaining time.
---------------------------------------------------------*/
void SJF_Preemptive(vector<Process> p) {
    int n = p.size();
    int completed = 0, time = 0;
    float totalWT = 0, totalTAT = 0;

    for (auto &x : p) x.remaining = x.burst;

    cout << "\n--- SJF (Preemptive) Scheduling ---\n";

    while (completed < n) {
        int idx = -1, minRemaining = 1e9;

        // Find process with smallest remaining time
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].remaining < minRemaining) {
                minRemaining = p[i].remaining;
                idx = i;
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        p[idx].remaining--;
        time++;

        if (p[idx].remaining == 0) {
            completed++;
            int finishTime = time;
            p[idx].turnaround = finishTime - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            totalWT += p[idx].waiting;
            totalTAT += p[idx].turnaround;
        }
    }

    cout << "PID\tAT\tBT\tWT\tTAT\n";
    for (auto &x : p)
        cout << x.pid << "\t" << x.arrival << "\t" << x.burst << "\t" << x.waiting << "\t" << x.turnaround << "\n";

    cout << "Average WT = " << totalWT / n << ", Average TAT = " << totalTAT / n << "\n";
}



/*--------------------------------------------------------
 🔵 4. Priority Scheduling - Non-Preemptive
---------------------------------------------------------*/
void Priority_NonPreemptive(vector<Process> p) {
    int n = p.size();
    int completed = 0, currentTime = 0;
    float totalWT = 0, totalTAT = 0;
    vector<int> done(n, 0);

    cout << "\n--- Priority (Non-Preemptive) Scheduling ---\n";

    while (completed < n) {
        int idx = -1, highest = 1e9;

        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && !done[i] && p[i].priority < highest) {
                highest = p[i].priority;
                idx = i;
            }
        }

        if (idx == -1) {
            currentTime++;
            continue;
        }

        done[idx] = 1;
        p[idx].waiting = currentTime - p[idx].arrival;
        currentTime += p[idx].burst;
        p[idx].turnaround = p[idx].waiting + p[idx].burst;
        completed++;

        totalWT += p[idx].waiting;
        totalTAT += p[idx].turnaround;
    }

    cout << "PID\tAT\tBT\tPR\tWT\tTAT\n";
    for (auto &x : p)
        cout << x.pid << "\t" << x.arrival << "\t" << x.burst << "\t" << x.priority << "\t" << x.waiting << "\t" << x.turnaround << "\n";

    cout << "Average WT = " << totalWT / n << ", Average TAT = " << totalTAT / n << "\n";
}



/*--------------------------------------------------------
 🟣 5. Round Robin Scheduling - Preemptive
---------------------------------------------------------*/
void RoundRobin(vector<Process> p, int tq) {
    int n = p.size();
    queue<int> q;
    vector<int> remaining(n), done(n, 0), inQueue(n, 0);
    float totalWT = 0, totalTAT = 0;
    int time = 0, completed = 0;

    for (int i = 0; i < n; i++) remaining[i] = p[i].burst;

    cout << "\n--- Round Robin Scheduling ---\n";

    while (completed < n) {
        // 🟢 First, add all newly arrived processes
        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && !done[i] && p[i].arrival <= time) {
                q.push(i);
                inQueue[i] = 1;
            }
        }

        // 🟡 If queue is empty, CPU idle → increase time
        if (q.empty()) {
            time++;
            continue;
        }

        int idx = q.front();
        q.pop();
        inQueue[idx] = 0;

        int exec = min(tq, remaining[idx]);
        remaining[idx] -= exec;
        time += exec;

        // 🟢 After execution, add newly arrived processes
        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && !done[i] && p[i].arrival <= time) {
                q.push(i);
                inQueue[i] = 1;
            }
        }

        if (remaining[idx] > 0) {
            q.push(idx);
            inQueue[idx] = 1;
        } else {
            done[idx] = 1;
            completed++;
            p[idx].turnaround = time - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            totalWT += p[idx].waiting;
            totalTAT += p[idx].turnaround;
        }
    }

    cout << "PID\tAT\tBT\tWT\tTAT\n";
    for (auto &x : p)
        cout << x.pid << "\t" << x.arrival << "\t" << x.burst << "\t"
             << x.waiting << "\t" << x.turnaround << "\n";

    cout << "Average WT = " << totalWT / n
         << ", Average TAT = " << totalTAT / n << "\n";
}



void round(vector<Process> p, int tq){
      int n = p.size();
    queue<int> q;
    vector<int> remaining(n), done(n, 0), inQueue(n, 0);
    float totalWT = 0, totalTAT = 0;
    int time = 0, completed = 0;

    for (int i = 0; i < n; i++) remaining[i] = p[i].burst;
    cout << "\n--- Round Robin Scheduling ---\n";

    while(completed < n){
        //  add karo process with arrival time less that current time 

        for(int i = 0;i<n;i++){
            if(!done[i] && !inQueue[i] && p[i].arrival <= time){
                q.push(i);
                inQueue[i]=1;
            }
        }

        if (q.empty()) {
            time++;
            continue;
        }



        int idx = q.front();
        q.pop();
        inQueue[idx]=0;
        int ti  = min(tq,remaining[idx]);
        remaining[idx]-=ti;
        time+=ti;

         for(int i = 0;i<n;i++){
            if(!done[i] && !inQueue[i] && p[i].arrival <= time){
                q.push(i);
                inQueue[i]=1;
            }
        }

        if(remaining[idx] > 0 ){
            // done[idx]=1;
            q.push(idx);

            inQueue[idx]=1;
        }else{

            done[idx]=1;
            
            p[idx].turnaround = time - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;

            totalWT += p[idx].waiting;
            totalTAT += p[idx].turnaround;

            completed++;
        }


        // if q is empty then increase time and continue



        // uopdate  reamoing time taht process 
        
        

        /// NOw agina add add karo process with arrival time less that current time 
    }


}
/*--------------------------------------------------------
 🧩 MAIN FUNCTION
---------------------------------------------------------*/

int main() {

    vector<Process> p = {
        {1, 0, 8, 2},   // arrives first
        {2, 1, 4, 1},   // arrives second, highest priority
        {3, 2, 9, 3},   // medium priority
        {4, 3, 5, 2}    // same priority as P1, arrives later
    };
    int choice;
    cout << "\nSelect Scheduling Algorithm:\n";
    cout << "1. FCFS\n2. SJF (Non-Preemptive)\n3. SJF (Preemptive)\n4. Priority (Non-Preemptive)\n5. Round Robin\n";
    cout << "Enter choice: ";
    cin >> choice;

    switch (choice) {
        case 1: FCFS(p); break;
        case 2: SJF_NonPreemptive(p); break;
        case 3: SJF_Preemptive(p); break;
        case 4: Priority_NonPreemptive(p); break;
        case 5: {
            int tq;
            cout << "Enter Time Quantum: ";
            cin >> tq;
            RoundRobin(p, tq);
            break;
        }
        default: cout << "Invalid Choice!\n";
    }

    return 0;
}