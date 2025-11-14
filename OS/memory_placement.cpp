#include <bits/stdc++.h>
using namespace std;

// Function to print allocation results
void printAllocation(const vector<int>& process, const vector<int>& allocation) {
    cout << "\nProcess\tProcess Size\tBlock Allocated\n";
    for (int i = 0; i < process.size(); i++) {
        cout << i + 1 << "\t" << process[i] << "\t\t";
        if (allocation[i] != -1)
            cout << allocation[i] + 1;
        else
            cout << "Not Allocated";
        cout << endl;
    }
}

// ---------------- FIRST FIT ----------------
void firstFit(vector<int> blocks, vector<int> process) {
    vector<int> allocation(process.size(), -1);

    cout << "\n--- First Fit Allocation ---\n";
    for (int i = 0; i < process.size(); i++) {
        for (int j = 0; j < blocks.size(); j++) {
            if (blocks[j] >= process[i]) {
                allocation[i] = j;
                blocks[j] -= process[i];
                break;
            }
        }
    }
    printAllocation(process, allocation);
}

// ---------------- BEST FIT ----------------
void bestFit(vector<int> blocks, vector<int> process) {
    vector<int> allocation(process.size(), -1);

    cout << "\n--- Best Fit Allocation (Using Difference) ---\n";
    for (int i = 0; i < process.size(); i++) {
        int bestIdx = -1;
        int minDiff = INT_MAX;

        for (int j = 0; j < blocks.size(); j++) {
            if (blocks[j] >= process[i]) {
                int diff = blocks[j] - process[i];
                if (diff < minDiff) {
                    minDiff = diff;
                    bestIdx = j;
                }
            }
        }

        if (bestIdx != -1) {
            allocation[i] = bestIdx;
            blocks[bestIdx] -= process[i];
        }
    }

    printAllocation(process, allocation);
}

// ---------------- WORST FIT ----------------
void worstFit(vector<int> blocks, vector<int> process) {
    vector<int> allocation(process.size(), -1);

    cout << "\n--- Worst Fit Allocation (Using Difference) ---\n";
    for (int i = 0; i < process.size(); i++) {
        int worstIdx = -1;
        int maxDiff = -1;

        for (int j = 0; j < blocks.size(); j++) {
            if (blocks[j] >= process[i]) {
                int diff = blocks[j] - process[i];
                if (diff > maxDiff) {
                    maxDiff = diff;
                    worstIdx = j;
                }
            }
        }

        if (worstIdx != -1) {
            allocation[i] = worstIdx;
            blocks[worstIdx] -= process[i];
        }
    }

    printAllocation(process, allocation);
}

// ---------------- NEXT FIT ----------------
void nextFit(vector<int> blocks, vector<int> process) {
    vector<int> allocation(process.size(), -1);
    int j = 0; // start position (keep track of last allocated block)

    cout << "\n--- Next Fit Allocation ---\n";
    for (int i = 0; i < process.size(); i++) {
        int count = 0; // count to avoid infinite loop
        bool allocated = false;

        while (count < blocks.size()) {
            if (blocks[j] >= process[i]) {
                allocation[i] = j;
                blocks[j] -= process[i];
                allocated = true;
                break;
            }
            j = (j + 1) % blocks.size();
            count++;
        }

        if (allocated)
            j = (j + 1) % blocks.size(); // next search starts from next block
    }

    printAllocation(process, allocation);
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int nBlocks, nProcess;
    cout << "Enter number of memory blocks: ";
    cin >> nBlocks;

    cout << "Enter number of processes: ";
    cin >> nProcess;

    vector<int> blocks(nBlocks);
    vector<int> process(nProcess);

    cout << "\nEnter sizes of blocks:\n";
    for (int i = 0; i < nBlocks; i++) {
        cout << "Block " << i + 1 << ": ";
        cin >> blocks[i];
    }

    cout << "\nEnter sizes of processes:\n";
    for (int i = 0; i < nProcess; i++) {
        cout << "Process " << i + 1 << ": ";
        cin >> process[i];
    }

    // Run all algorithms
    firstFit(blocks, process);
    bestFit(blocks, process);
    worstFit(blocks, process);
    nextFit(blocks, process);

    return 0;
}
