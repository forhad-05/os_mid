#include <bits/stdc++.h>
using namespace std;
int main() {
int n, tq;
cout << "Enter number of processes: ";
cin >> n;
cout << "Enter Time Quantum: ";
cin >> tq;
vector<int> at(n), bt(n), rt(n), id(n);
vector<int> ct(n), wt(n), tat(n);
for (int i = 0; i < n; i++) {
id[i] = i + 1;
cout << "P" << i + 1 << " Arrival Time: ";
cin >> at[i];
cout << "P" << i + 1 << " Burst Time: ";
cin >> bt[i];
rt[i] = bt[i];
}
queue<int> q;
vector<bool> inq(n, false);
int time = 0, done = 0;
double total_wt = 0, total_tat = 0;
cout << "\nGantt Chart:\n";
// push all processes that arrive at time 0
for (int i = 0; i < n; i++) {
if (at[i] == 0) {
q.push(i);
inq[i] = true;
}
}
while (done < n) {
// if queue empty → CPU idle
if (q.empty()) {
cout << time << " Idle ";
time++;
// add newly arrived processes
for (int i = 0; i < n; i++) {
if (!inq[i] && at[i] <= time && rt[i] > 0) {
q.push(i);
inq[i] = true;
}
}
continue;
}
int i = q.front();
q.pop();
cout << time << " P" << id[i] << " ";
int exec = min(tq, rt[i]);
rt[i] -= exec;
time += exec;
// add newly arrived processes during execution
for (int j = 0; j < n; j++) {
if (!inq[j] && at[j] <= time && rt[j] > 0) {
q.push(j);
inq[j] = true;
}
}
if (rt[i] > 0) {
q.push(i);
} else {
ct[i] = time;
tat[i] = ct[i] - at[i];
wt[i] = tat[i] - bt[i];
total_wt += wt[i];
total_tat += tat[i];
done++;
}
}
cout << time << "\n\n";
// Table
cout << "Process\tAT\tBT\tCT\tWT\tTAT\n";
for (int i = 0; i < n; i++) {
cout << "P" << id[i] << "\t"
<< at[i] << "\t"
<< bt[i] << "\t"
<< ct[i] << "\t"
<< wt[i] << "\t"
<< tat[i] << "\n";
}
cout << fixed << setprecision(2);
cout << "\nAverage WT: " << total_wt / n << endl;
cout << "Average TAT: " << total_tat / n << endl;
return 0;
}