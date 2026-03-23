#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion;
};

void calculatetimes(vector<Process>& p, vector<int>& waitingtime, vector<int>& turnaroundtime) {
    for (int i = 0; i < p.size(); i++) {
        turnaroundtime[i] = p[i].completion - p[i].arrival;
        waitingtime[i] = turnaroundtime[i] - p[i].burst; 
    }
}

//first come first serve function
void FCFS(vector<Process> processes, ofstream& out) {
    sort(processes.begin(), processes.end(), [](Process a, Process b) {
        return a.arrival < b.arrival;
    });
    int time = 0; 
    for (int i = 0; i < processes.size(); i++) {
        if (time < processes[i].arrival) {
            time = processes[i].arrival;
        }
        time = time + processes[i].burst;
        processes[i].completion = time;
    }

    vector<int> waitingtime(processes.size());
    vector<int> turnaroundtime(processes.size());
    double averagewait = 0;
    double averageturnaround = 0;


    calculatetimes(processes, waitingtime, turnaroundtime);
    out << "- First Come First Serve -" << endl; 

    for (int i = 0; i < processes.size(); i++) {
        out << "Process " << processes[i].id
            << "| Waiting Time: " << waitingtime[i]
            << " - Turnaround Time: " << turnaroundtime[i] << endl;
        averagewait += waitingtime[i]; 
        averageturnaround += turnaroundtime[i];
    }
    averagewait = averagewait / processes.size();
    averageturnaround = averageturnaround / processes.size();
    out << "Average Waiting Time: " << averagewait << endl; 
    out << "Average Turnaround Time: " << averageturnaround << endl << endl;
}

//shortest job first function
void SJF(vector<Process> processes, ofstream& out) {
    int totalsize = processes.size();
    int completed = 0;
    int time = 0;
    vector<bool> finished(totalsize, false);

    while (completed<totalsize) {
        int index = -1;
        int smallest = 100000; 
        for (int i = 0; i < totalsize; i++) {
            if (!finished[i] && processes[i].arrival <= time) {
                if (processes[i].burst < smallest) {
                    smallest = processes[i].burst;
                    index = i;
                }
            }
        }
        if (index == -1) {
            time++;
            continue;
        }
        time = time + processes[index].burst;
        processes[index].completion = time;
        finished[index] = true;
        completed++;
    }
    double averagewait = 0;
    double averageturnaround = 0;
    vector<int> waitingtime(totalsize);
    vector<int> turnaroundtime(totalsize);

    calculatetimes(processes, waitingtime, turnaroundtime);

    out << "- Shortest Job First -" << endl;
    for (int i = 0; i < totalsize; i++) {
        out << "Process " << processes[i].id
            << "| Waiting Time: " << waitingtime[i]
            << " - Turnaround Time: " << turnaroundtime[i] << endl;
        averagewait += waitingtime[i];
        averageturnaround += turnaroundtime[i];
    }

    averagewait = averagewait/totalsize;
    averageturnaround = averageturnaround/totalsize;
    out << "Average Waiting Time: " << averagewait << endl;
    out << "Average Turnaround Time: " << averageturnaround << endl << endl;
}

//round robin function
void RR(vector<Process> processes, int timeframe, ofstream& out) {
    int totalsize = processes.size();
    queue<int> queue;

    sort(processes.begin(), processes.end(), [](Process a, Process b) {
        return a.arrival < b.arrival;
    });
    
    for (int i = 0; i < totalsize; i++) {
        processes[i].remaining = processes[i].burst;
    }

    vector<bool> atqueue(totalsize, false);
    int time = processes[0].arrival;
    queue.push(0);
    atqueue[0] = true;

    while (!queue.empty()) {
        int i = queue.front();
        queue.pop();
        if (time < processes[i].arrival) {
            time = processes[i].arrival;
        } 
        int runtime;
        if (processes[i].remaining < timeframe) {
            runtime = processes[i].remaining;
        } else {
            runtime = timeframe;
        }
        time = time + runtime;
        processes[i].remaining = processes[i].remaining - runtime; 

        for (int j = 0; j < totalsize; j++) {
            if (!atqueue[j] && processes[j].arrival <= time) {
                queue.push(j);
                atqueue[j] = true;
            }
        }

        if (processes[i].remaining > 0) {
            queue.push(i);
        } else {
            processes[i].completion = time;
        }
    }
    double averagewait = 0;
    double averageturnaround = 0;
    vector<int> waitingtime(totalsize);
    vector<int> turnaroundtime(totalsize);

    calculatetimes(processes, waitingtime, turnaroundtime);

    out << "- Round Robin -" << endl;

    for (int i = 0; i < totalsize; i++) {
        out << "Process " << processes[i].id
            << "| Waiting Time: " << waitingtime[i]
            << " - Turnaround Time: " << turnaroundtime[i] << endl;
        averagewait += waitingtime[i];
        averageturnaround += turnaroundtime[i];
    }
    averagewait = averagewait/totalsize;
    averageturnaround = averageturnaround/totalsize;

    out << "Average Waiting Time: " << averagewait << endl;
    out << "Average Turnaround Time: " << averageturnaround << endl << endl;
}

int main() {
    ifstream inputFile("input.txt");
    ofstream outputFile("output.txt");
    int totalsize;
    inputFile >> totalsize;

    vector<Process> processes(totalsize);
    for (int i = 0; i<totalsize; i++) {
        processes[i].id = i + 1; 
        inputFile >> processes[i].arrival >> processes[i].burst;
    }
    int timeframe;
    inputFile >> timeframe;

    FCFS(processes, outputFile);
    SJF(processes, outputFile);
    RR(processes, timeframe, outputFile);

    inputFile.close();
    outputFile.close();

    cout << "Process complete." << endl << "Check output.txt" << endl;
    return 0;
}