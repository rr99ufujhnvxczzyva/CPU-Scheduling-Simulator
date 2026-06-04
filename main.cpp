#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <algorithm>
#include <string>
#include <limits>
#include <unistd.h>

using namespace std;

struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;
    int remainingTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    bool started;
    int firstStartTime;
};

struct GanttEntry {
    string label;
    int start;
    int end;
};

struct Result {
    vector<Process> processes;
    vector<GanttEntry> gantt;
    double avgWT = 0.0;
    double avgTAT = 0.0;
    double cpuUtil = 0.0;
};

void welcomeScreen() {
    cout << "\n";
    cout <<
"====================================================\n";
    cout << "            CPU SCHEDULING SIMULATOR\n";
    cout <<
"====================================================\n";
    cout << "Name       : Rishad Imtinan\n";
    cout << "Student ID : 2023-3-60-014\n";
    cout << "Course     : CSE-325\n";
    cout << "Department : CSE\n";
    cout <<
"====================================================\n";
    cout << "          Welcome to the Simulator\n";
    cout <<
"====================================================\n";
    cout << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void thankYouScreen() {
    cout << "\n";
    cout <<
"====================================================\n";
    cout << "                    THANK YOU\n";
    cout <<
"====================================================\n";
    cout << "Thank you for using the CPU Scheduling Simulator\n";
    cout << "Developed by : Rishad Imtinan\n";
    cout << "Student ID   : 2023-3-60-014\n";
    cout << "Course       : CSE-325\n";
    cout << "Department   : CSE\n";
    cout <<
"====================================================\n";
    cout << "Program Ended Successfully\n";
}

void aboutProject() {
    cout <<
"\n====================================================\n";
    cout << "                   ABOUT PROJECT\n";
    cout <<
"====================================================\n";
    cout << "Project Name : CPU Scheduling Simulator\n";
    cout << "Developer    : Rishad Imtinan\n";
    cout << "Student ID   : 2023-3-60-014\n";
    cout << "Course       : CSE-325\n";
    cout << "Department   : CSE\n";
    cout << "Platform     : Ubuntu Linux\n";
    cout << "Language     : C++\n";
    cout << "Algorithms   : FCFS, SJF, Round Robin, Priority\n";
    cout << "Features     : Gantt Chart, CPU Utilization,\n";
    cout << "               Avg Waiting Time, Avg Turnaround Time,\n";
    cout << "               Comparison Module, Visual Simulation\n";
    cout <<
"====================================================\n";
}

void resetProcesses(vector<Process>& p) {
    for (auto& x : p) {
        x.remainingTime = x.burstTime;
        x.completionTime = 0;
        x.turnaroundTime = 0;
        x.waitingTime = 0;
        x.started = false;
        x.firstStartTime = -1;
    }
}

void inputCustomProcessesBasic(vector<Process>& p, int n) {
    p.clear();

    for (int i = 0; i < n; i++) {
        Process temp{};
        temp.pid = i + 1;

        cout << "\nProcess P" << temp.pid << ":\n";

        do {
            cout << "Enter Arrival Time: ";
            cin >> temp.arrivalTime;
            if (temp.arrivalTime < 0)
                cout << "Invalid input! Arrival Time cannot be negative.\n";
        } while (temp.arrivalTime < 0);

        do {
            cout << "Enter Burst Time: ";
            cin >> temp.burstTime;
            if (temp.burstTime <= 0)
                cout << "Invalid input! Burst Time must be greater than 0.\n";
        } while (temp.burstTime <= 0);

        temp.priority = 0;
        temp.remainingTime = temp.burstTime;
        temp.started = false;
        temp.firstStartTime = -1;

        p.push_back(temp);
    }
}

void inputCustomProcessesWithPriority(vector<Process>& p, int n) {
    p.clear();

    for (int i = 0; i < n; i++) {
        Process temp{};
        temp.pid = i + 1;

        cout << "\nProcess P" << temp.pid << ":\n";

        do {
            cout << "Enter Arrival Time: ";
            cin >> temp.arrivalTime;
            if (temp.arrivalTime < 0)
                cout << "Invalid input! Arrival Time cannot be negative.\n";
        } while (temp.arrivalTime < 0);

        do {
            cout << "Enter Burst Time: ";
            cin >> temp.burstTime;
            if (temp.burstTime <= 0)
                cout << "Invalid input! Burst Time must be greater than 0.\n";
        } while (temp.burstTime <= 0);

        do {
            cout << "Enter Priority: ";
            cin >> temp.priority;
            if (temp.priority <= 0)
                cout << "Invalid input! Priority must be greater than 0.\n";
        } while (temp.priority <= 0);

        temp.remainingTime = temp.burstTime;
        temp.started = false;
        temp.firstStartTime = -1;

        p.push_back(temp);
    }
}

void loadDemoProcessesBasic(vector<Process>& p) {
    p.clear();
    p.push_back({1, 0, 8, 0, 8, 0, 0, 0, false, -1});
    p.push_back({2, 1, 4, 0, 4, 0, 0, 0, false, -1});
    p.push_back({3, 2, 2, 0, 2, 0, 0, 0, false, -1});
    p.push_back({4, 3, 1, 0, 1, 0, 0, 0, false, -1});
    cout << "\nDemo input loaded successfully.\n";
}

void loadDemoProcessesWithPriority(vector<Process>& p) {
    p.clear();
    p.push_back({1, 0, 8, 3, 8, 0, 0, 0, false, -1});
    p.push_back({2, 1, 4, 1, 4, 0, 0, 0, false, -1});
    p.push_back({3, 2, 2, 4, 2, 0, 0, 0, false, -1});
    p.push_back({4, 3, 1, 2, 1, 0, 0, 0, false, -1});
    cout << "\nDemo input loaded successfully.\n";
}

void getProcessesBasic(vector<Process>& p) {
    int inputChoice;
    cout << "\n=====================================\n";
    cout << "1. Enter Custom Input\n";
    cout << "2. Use Demo Input\n";
    cout << "Enter your choice: ";
    cin >> inputChoice;

    if (inputChoice == 2) {
        loadDemoProcessesBasic(p);
    } else {
        int n;
        do {
            cout << "\nEnter number of processes: ";
            cin >> n;
            if (n <= 0)
                cout << "Invalid input! Number of processes must be greater than
0.\n";
        } while (n <= 0);

        inputCustomProcessesBasic(p, n);
    }
}

void getProcessesWithPriority(vector<Process>& p) {
    int inputChoice;
    cout << "\n=====================================\n";
    cout << "1. Enter Custom Input\n";
    cout << "2. Use Demo Input\n";
    cout << "Enter your choice: ";
    cin >> inputChoice;

    if (inputChoice == 2) {
        loadDemoProcessesWithPriority(p);
    } else {
        int n;
        do {
            cout << "\nEnter number of processes: ";
            cin >> n;
            if (n <= 0)
                cout << "Invalid input! Number of processes must be greater than
0.\n";
        } while (n <= 0);

        inputCustomProcessesWithPriority(p, n);
    }
}

void displayProcessesBasic(const vector<Process>& p) {
    cout <<
"\n====================================================\n";
    cout << "            ENTERED PROCESS INFORMATION\n";
    cout <<
"====================================================\n";
    cout << "PID\tArrival Time\tBurst Time\n";
    cout <<
"====================================================\n";

    for (const auto& x : p) {
        cout << "P" << x.pid << "\t" << x.arrivalTime << "\t\t" << x.burstTime <<
"\n";
    }

    cout <<
"====================================================\n";
}

void displayProcessesWithPriority(const vector<Process>& p) {
    cout <<
"\n====================================================\n";
    cout << "            ENTERED PROCESS INFORMATION\n";
    cout <<
"====================================================\n";
    cout << "PID\tArrival Time\tBurst Time\tPriority\n";
    cout <<
"====================================================\n";

    for (const auto& x : p) {
        cout << "P" << x.pid << "\t" << x.arrivalTime << "\t\t" << x.burstTime <<
"\t\t" << x.priority << "\n";
    }

    cout <<
"====================================================\n";
    cout << "Note: Smaller priority number = Higher priority\n";
}

void addGantt(vector<GanttEntry>& gantt, const string& label, int start,
int end) {
    if (start == end) return;

    if (!gantt.empty() && gantt.back().label == label && gantt.back().end ==
start) {
        gantt.back().end = end;
    } else {
        gantt.push_back({label, start, end});
    }
}

int countContextSwitches(const vector<GanttEntry>& gantt) {
    int switches = 0;
    string prev = "";

    for (const auto& g : gantt) {
        if (g.label == "IDLE") continue;
        if (!prev.empty() && prev != g.label) switches++;
        prev = g.label;
    }
    return switches;
}

double getAlgorithmOverhead(const string& algorithmName) {
    if (algorithmName == "FCFS") return 0.20;
    if (algorithmName == "SJF Non-Preemptive") return 0.50;
    if (algorithmName == "SJF Preemptive") return 1.10;
    if (algorithmName == "Round Robin") return 1.60;
    if (algorithmName == "Priority Scheduling") return 0.80;
    return 0.50;
}

double calculateCPUUtilizationWithOverhead(const
vector<GanttEntry>& gantt, const string& algorithmName) {
    if (gantt.empty()) return 0.0;

    double busyTime = 0.0;
    double totalTime = static_cast<double>(gantt.back().end);

    for (const auto& g : gantt) {
        if (g.label != "IDLE") busyTime += (g.end - g.start);
    }

    totalTime += countContextSwitches(gantt) *
getAlgorithmOverhead(algorithmName);

    if (totalTime <= 0.0) return 0.0;
    return (busyTime / totalTime) * 100.0;
}

void calculateAverages(Result& r, const string& algorithmName) {
    double totalWT = 0.0, totalTAT = 0.0;

    for (const auto& x : r.processes) {
        totalWT += x.waitingTime;
        totalTAT += x.turnaroundTime;
    }

    if (!r.processes.empty()) {
        r.avgWT = totalWT / r.processes.size();
        r.avgTAT = totalTAT / r.processes.size();
    }

    r.cpuUtil = calculateCPUUtilizationWithOverhead(r.gantt,
algorithmName);
}

void printGanttChart(const vector<GanttEntry>& gantt) {
    cout << "\nGantt Chart:\n";

    if (gantt.empty()) {
        cout << "No execution data.\n";
        return;
    }

    const int width = 8;

    for (size_t i = 0; i < gantt.size(); i++) {
        cout << "+";
        for (int j = 0; j < width; j++) cout << "-";
    }
    cout << "+\n";

    for (const auto& g : gantt) {
        cout << "|";
        int padding = width - static_cast<int>(g.label.size());
        int left = padding / 2;
        int right = padding - left;

        for (int i = 0; i < left; i++) cout << " ";
        cout << g.label;
        for (int i = 0; i < right; i++) cout << " ";
    }
    cout << "|\n";

    for (size_t i = 0; i < gantt.size(); i++) {
        cout << "+";
        for (int j = 0; j < width; j++) cout << "-";
    }
    cout << "+\n";

    cout << setw(2) << gantt[0].start;
    for (const auto& g : gantt) {
        cout << setw(width + 1) << g.end;
    }
    cout << "\n";
}

void animateGanttChart(const vector<GanttEntry>& gantt) {
    cout << "\nSimulating CPU Execution...\n\n";

    vector<GanttEntry> temp;
    for (size_t i = 0; i < gantt.size(); i++) {
        temp.push_back(gantt[i]);
        cout << "Running " << gantt[i].label << " ...\n";
        printGanttChart(temp);
        cout << "\n";
        sleep(1);
    }
}

void printResultTable(const Result& r, bool showPriority = false) {
    cout << fixed << setprecision(2);

    if (showPriority) {
        cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n";
        cout <<
"=================================================\n";
        for (const auto& x : r.processes) {
            cout << "P" << x.pid << "\t" << x.arrivalTime << "\t" << x.burstTime
<< "\t" << x.priority
                 << "\t" << x.completionTime << "\t" << x.turnaroundTime << "\t"
<< x.waitingTime << "\n";
        }
    } else {
        cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
        cout << "=========================================\n";
        for (const auto& x : r.processes) {
            cout << "P" << x.pid << "\t" << x.arrivalTime << "\t" << x.burstTime
                 << "\t" << x.completionTime << "\t" << x.turnaroundTime << "\t"
<< x.waitingTime << "\n";
        }
    }

    cout << "=========================================\n";
    cout << "Average Waiting Time   : " << r.avgWT << "\n";
    cout << "Average Turnaround Time: " << r.avgTAT << "\n";
    cout << "CPU Utilization        : " << r.cpuUtil << "%\n";
}

bool arrivalThenPid(const Process& a, const Process& b) {
    if (a.arrivalTime != b.arrivalTime) return a.arrivalTime < b.arrivalTime;
    return a.pid < b.pid;
}

Result fcfs(vector<Process> p) {
    resetProcesses(p);
    sort(p.begin(), p.end(), arrivalThenPid);

    Result r;
    r.processes = p;
    int time = 0;

    for (auto& x : r.processes) {
        if (time < x.arrivalTime) {
            addGantt(r.gantt, "IDLE", time, x.arrivalTime);
            time = x.arrivalTime;
        }

        int start = time;
        if (!x.started) {
            x.started = true;
            x.firstStartTime = start;
        }

        time += x.burstTime;
        x.completionTime = time;
        x.turnaroundTime = x.completionTime - x.arrivalTime;
        x.waitingTime = x.turnaroundTime - x.burstTime;

        addGantt(r.gantt, "P" + to_string(x.pid), start, time);
    }

    calculateAverages(r, "FCFS");
    sort(r.processes.begin(), r.processes.end(), [](const Process& a, const
Process& b) { return a.pid < b.pid; });
    return r;
}

Result sjfNonPreemptive(vector<Process> p) {
    resetProcesses(p);
    Result r;
    r.processes = p;

    int n = static_cast<int>(r.processes.size());
    vector<bool> done(n, false);
    int completed = 0;
    int time = 0;

    while (completed < n) {
        int idx = -1;
        int minBT = 1000000000;

        for (int i = 0; i < n; i++) {
            if (!done[i] && r.processes[i].arrivalTime <= time) {
                if (r.processes[i].burstTime < minBT) {
                    minBT = r.processes[i].burstTime;
                    idx = i;
                } else if (r.processes[i].burstTime == minBT) {
                    if (idx == -1 ||
                        r.processes[i].arrivalTime < r.processes[idx].arrivalTime ||
                        (r.processes[i].arrivalTime == r.processes[idx].arrivalTime &&
                         r.processes[i].pid < r.processes[idx].pid)) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            addGantt(r.gantt, "IDLE", time, time + 1);
            time++;
            continue;
        }

        int start = time;
        if (!r.processes[idx].started) {
            r.processes[idx].started = true;
            r.processes[idx].firstStartTime = start;
        }

        time += r.processes[idx].burstTime;
        r.processes[idx].completionTime = time;
        r.processes[idx].turnaroundTime = time -
r.processes[idx].arrivalTime;
        r.processes[idx].waitingTime = r.processes[idx].turnaroundTime -
r.processes[idx].burstTime;

        addGantt(r.gantt, "P" + to_string(r.processes[idx].pid), start, time);

        done[idx] = true;
        completed++;
    }

    calculateAverages(r, "SJF Non-Preemptive");
    sort(r.processes.begin(), r.processes.end(), [](const Process& a, const
Process& b) { return a.pid < b.pid; });
    return r;
}

Result sjfPreemptive(vector<Process> p) {
    resetProcesses(p);
    Result r;
    r.processes = p;

    int n = static_cast<int>(r.processes.size());
    int completed = 0;
    int time = 0;

    while (completed < n) {
        int idx = -1;
        int minRemaining = 1000000000;

        for (int i = 0; i < n; i++) {
            if (r.processes[i].arrivalTime <= time &&
r.processes[i].remainingTime > 0) {
                if (r.processes[i].remainingTime < minRemaining) {
                    minRemaining = r.processes[i].remainingTime;
                    idx = i;
                } else if (r.processes[i].remainingTime == minRemaining) {
                    if (idx == -1 ||
                        r.processes[i].arrivalTime < r.processes[idx].arrivalTime ||
                        (r.processes[i].arrivalTime == r.processes[idx].arrivalTime &&
                         r.processes[i].pid < r.processes[idx].pid)) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            addGantt(r.gantt, "IDLE", time, time + 1);
            time++;
            continue;
        }

        if (!r.processes[idx].started) {
            r.processes[idx].started = true;
            r.processes[idx].firstStartTime = time;
        }

        addGantt(r.gantt, "P" + to_string(r.processes[idx].pid), time, time + 1);
        r.processes[idx].remainingTime--;
        time++;

        if (r.processes[idx].remainingTime == 0) {
            r.processes[idx].completionTime = time;
            r.processes[idx].turnaroundTime = time -
r.processes[idx].arrivalTime;
            r.processes[idx].waitingTime = r.processes[idx].turnaroundTime -
r.processes[idx].burstTime;
            completed++;
        }
    }

    calculateAverages(r, "SJF Preemptive");
    sort(r.processes.begin(), r.processes.end(), [](const Process& a, const
Process& b) { return a.pid < b.pid; });
    return r;
}

Result priorityScheduling(vector<Process> p) {
    resetProcesses(p);
    Result r;
    r.processes = p;

    int n = static_cast<int>(r.processes.size());
    vector<bool> done(n, false);
    int completed = 0;
    int time = 0;

    while (completed < n) {
        int idx = -1;
        int bestPriority = 1000000000;

        for (int i = 0; i < n; i++) {
            if (!done[i] && r.processes[i].arrivalTime <= time) {
                if (r.processes[i].priority < bestPriority) {
                    bestPriority = r.processes[i].priority;
                    idx = i;
                } else if (r.processes[i].priority == bestPriority) {
                    if (idx == -1 ||
                        r.processes[i].arrivalTime < r.processes[idx].arrivalTime ||
                        (r.processes[i].arrivalTime == r.processes[idx].arrivalTime &&
                         r.processes[i].pid < r.processes[idx].pid)) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            addGantt(r.gantt, "IDLE", time, time + 1);
            time++;
            continue;
        }

        int start = time;
        if (!r.processes[idx].started) {
            r.processes[idx].started = true;
            r.processes[idx].firstStartTime = start;
        }

        time += r.processes[idx].burstTime;
        r.processes[idx].completionTime = time;
        r.processes[idx].turnaroundTime = time -
r.processes[idx].arrivalTime;
        r.processes[idx].waitingTime = r.processes[idx].turnaroundTime -
r.processes[idx].burstTime;

        addGantt(r.gantt, "P" + to_string(r.processes[idx].pid), start, time);

        done[idx] = true;
        completed++;
    }

    calculateAverages(r, "Priority Scheduling");
    sort(r.processes.begin(), r.processes.end(), [](const Process& a, const
Process& b) { return a.pid < b.pid; });
    return r;
}

Result roundRobin(vector<Process> p, int quantum) {
    resetProcesses(p);
    sort(p.begin(), p.end(), arrivalThenPid);

    Result r;
    r.processes = p;

    int n = static_cast<int>(r.processes.size());
    queue<int> q;
    vector<bool> added(n, false);

    int time = 0;
    int completed = 0;

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (!added[i] && r.processes[i].arrivalTime <= time) {
                q.push(i);
                added[i] = true;
            }
        }

        if (q.empty()) {
            int nextArrival = 1000000000;
            for (int i = 0; i < n; i++) {
                if (!added[i]) nextArrival = min(nextArrival,
r.processes[i].arrivalTime);
            }

            if (nextArrival != 1000000000 && time < nextArrival) {
                addGantt(r.gantt, "IDLE", time, nextArrival);
                time = nextArrival;
                continue;
            }
        }

        if (q.empty()) continue;

        int idx = q.front();
        q.pop();

        if (!r.processes[idx].started) {
            r.processes[idx].started = true;
            r.processes[idx].firstStartTime = time;
        }

        int runTime = min(quantum, r.processes[idx].remainingTime);
        int start = time;
        int end = time + runTime;

        addGantt(r.gantt, "P" + to_string(r.processes[idx].pid), start, end);

        time = end;
        r.processes[idx].remainingTime -= runTime;

        for (int i = 0; i < n; i++) {
            if (!added[i] && r.processes[i].arrivalTime <= time) {
                q.push(i);
                added[i] = true;
            }
        }

        if (r.processes[idx].remainingTime > 0) {
            q.push(idx);
        } else {
            r.processes[idx].completionTime = time;
            r.processes[idx].turnaroundTime = time -
r.processes[idx].arrivalTime;
            r.processes[idx].waitingTime = r.processes[idx].turnaroundTime -
r.processes[idx].burstTime;
            completed++;
        }
    }

    calculateAverages(r, "Round Robin");
    sort(r.processes.begin(), r.processes.end(), [](const Process& a, const
Process& b) { return a.pid < b.pid; });
    return r;
}

void showObservation(const string& title) {
    cout << "\nObservation:\n";

    if (title == "FCFS") {
        cout << "This algorithm executes processes in order of arrival.\n";
    } else if (title == "SJF Non-Preemptive") {
        cout << "This algorithm reduces waiting time by selecting the
shortest burst first.\n";
    } else if (title == "SJF Preemptive") {
        cout << "This algorithm always selects the shortest remaining
time.\n";
    } else if (title == "Round Robin") {
        cout << "This algorithm is fair because each process gets equal CPU
share.\n";
    } else if (title == "Priority Scheduling") {
        cout << "This algorithm executes higher priority processes first.\n";
    }
}

void showResult(const string& title, const Result& r, bool showPriority =
false, bool animate = false) {
    cout << "\n========== " << title << " ==========\n";
    if (animate) animateGanttChart(r.gantt);
    printGanttChart(r.gantt);
    printResultTable(r, showPriority);
    showObservation(title);
}

void compareAll(const vector<Process>& p, int quantum) {
    Result r1 = fcfs(p);
    Result r2 = sjfNonPreemptive(p);
    Result r3 = sjfPreemptive(p);
    Result r4 = roundRobin(p, quantum);
    Result r5 = priorityScheduling(p);

    cout << fixed << setprecision(2);
    cout << "\n================ Comparison Table
================\n";
    cout << left
         << setw(25) << "Algorithm"
         << setw(12) << "Avg WT"
         << setw(12) << "Avg TAT"
         << setw(12) << "CPU Util" << "\n";
    cout <<
"==================================================\n";

    cout << left << setw(25) << "FCFS"
         << setw(12) << r1.avgWT
         << setw(12) << r1.avgTAT
         << (to_string(r1.cpuUtil).substr(0, 5) + "%") << "\n";

    cout << left << setw(25) << "SJF Non-Preemptive"
         << setw(12) << r2.avgWT
         << setw(12) << r2.avgTAT
         << (to_string(r2.cpuUtil).substr(0, 5) + "%") << "\n";

    cout << left << setw(25) << "SJF Preemptive"
         << setw(12) << r3.avgWT
         << setw(12) << r3.avgTAT
         << (to_string(r3.cpuUtil).substr(0, 5) + "%") << "\n";

    cout << left << setw(25) << "Round Robin"
         << setw(12) << r4.avgWT
         << setw(12) << r4.avgTAT
         << (to_string(r4.cpuUtil).substr(0, 5) + "%") << "\n";

    cout << left << setw(25) << "Priority Scheduling"
         << setw(12) << r5.avgWT
         << setw(12) << r5.avgTAT
         << (to_string(r5.cpuUtil).substr(0, 5) + "%") << "\n";

    cout <<
"==================================================\n";

    string bestAlgo = "FCFS";
    double bestWT = r1.avgWT;
    double bestTAT = r1.avgTAT;
    double bestCPU = r1.cpuUtil;

    auto considerBest = [&](const string& name, const Result& r) {
        if (r.avgWT < bestWT) {
            bestWT = r.avgWT;
            bestTAT = r.avgTAT;
            bestCPU = r.cpuUtil;
            bestAlgo = name;
        } else if (r.avgWT == bestWT) {
            if (r.avgTAT < bestTAT) {
                bestWT = r.avgWT;
                bestTAT = r.avgTAT;
                bestCPU = r.cpuUtil;
                bestAlgo = name;
            } else if (r.avgTAT == bestTAT) {
                if (r.cpuUtil > bestCPU) {
                    bestWT = r.avgWT;
                    bestTAT = r.avgTAT;
                    bestCPU = r.cpuUtil;
                    bestAlgo = name;
                }
            }
        }
    };

    considerBest("SJF Non-Preemptive", r2);
    considerBest("SJF Preemptive", r3);
    considerBest("Round Robin", r4);
    considerBest("Priority Scheduling", r5);

    cout << "Best Algorithm based on Average Waiting Time: " << bestAlgo
<< "\n";
}

int main() {
    welcomeScreen();

    int choice;

    while (true) {
        cout << "\n=====================================\n";
        cout << "        CPU SCHEDULING MENU\n";
        cout << "=====================================\n";
        cout << "1. FCFS\n";
        cout << "2. SJF\n";
        cout << "3. Round Robin\n";
        cout << "4. Priority Scheduling\n";
        cout << "5. Compare All Algorithms\n";
        cout << "6. Visual Simulation\n";
        cout << "7. About Project\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 8) {
            thankYouScreen();
            break;
        }

        if (choice == 7) {
            aboutProject();
            continue;
        }

        if (choice < 1 || choice > 8) {
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        vector<Process> p;

        if (choice == 1) {
            getProcessesBasic(p);
            displayProcessesBasic(p);
            Result r = fcfs(p);
            showResult("FCFS", r, false);
        }
        else if (choice == 2) {
            getProcessesBasic(p);
            displayProcessesBasic(p);

            int sjfChoice;
            cout << "\n=========== SJF Menu ===========\n";
            cout << "1. Non-Preemptive SJF\n";
            cout << "2. Preemptive SJF\n";
            cout << "3. Back\n";
            cout << "Enter your choice: ";
            cin >> sjfChoice;

            if (sjfChoice == 1) {
                Result r = sjfNonPreemptive(p);
                showResult("SJF Non-Preemptive", r, false);
            }
            else if (sjfChoice == 2) {
                Result r = sjfPreemptive(p);
                showResult("SJF Preemptive", r, false);
            }
        }
        else if (choice == 3) {
            getProcessesBasic(p);
            displayProcessesBasic(p);

            int quantum;
            do {
                cout << "Enter Time Quantum: ";
                cin >> quantum;
                if (quantum <= 0)
                    cout << "Invalid input! Time Quantum must be greater than
0.\n";
            } while (quantum <= 0);

            Result r = roundRobin(p, quantum);
            showResult("Round Robin", r, false);
        }
        else if (choice == 4) {
            getProcessesWithPriority(p);
            displayProcessesWithPriority(p);
            Result r = priorityScheduling(p);
            showResult("Priority Scheduling", r, true);
        }
        else if (choice == 5) {
            getProcessesWithPriority(p);
            displayProcessesWithPriority(p);

            int quantum;
            do {
                cout << "Enter Time Quantum for Round Robin: ";
                cin >> quantum;
                if (quantum <= 0)
                    cout << "Invalid input! Time Quantum must be greater than
0.\n";
            } while (quantum <= 0);

            compareAll(p, quantum);
        }
        else if (choice == 6) {
            int visualChoice;
            cout << "\n======= Visual Simulation Menu =======\n";
            cout << "1. FCFS Simulation\n";
            cout << "2. SJF Non-Preemptive Simulation\n";
            cout << "3. SJF Preemptive Simulation\n";
            cout << "4. Round Robin Simulation\n";
            cout << "5. Priority Scheduling Simulation\n";
            cout << "Enter your choice: ";
            cin >> visualChoice;

            if (visualChoice == 1) {
                getProcessesBasic(p);
                displayProcessesBasic(p);
                Result r = fcfs(p);
                showResult("FCFS", r, false, true);
            }
            else if (visualChoice == 2) {
                getProcessesBasic(p);
                displayProcessesBasic(p);
                Result r = sjfNonPreemptive(p);
                showResult("SJF Non-Preemptive", r, false, true);
            }
            else if (visualChoice == 3) {
                getProcessesBasic(p);
                displayProcessesBasic(p);
                Result r = sjfPreemptive(p);
                showResult("SJF Preemptive", r, false, true);
            }
            else if (visualChoice == 4) {
                getProcessesBasic(p);
                displayProcessesBasic(p);

                int quantum;
                do {
                    cout << "Enter Time Quantum: ";
                    cin >> quantum;
                    if (quantum <= 0)
                        cout << "Invalid input! Time Quantum must be greater than
0.\n";
                } while (quantum <= 0);

                Result r = roundRobin(p, quantum);
                showResult("Round Robin", r, false, true);
            }
            else if (visualChoice == 5) {
                getProcessesWithPriority(p);
                displayProcessesWithPriority(p);
                Result r = priorityScheduling(p);
                showResult("Priority Scheduling", r, true, true);
            }
        }
    }

    return 0;
}
