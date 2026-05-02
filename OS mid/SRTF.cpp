#include <bits/stdc++.h>
using namespace std;
int main() {
int n;
cout << "Enter number of processes: ";
cin >> n;
vector<int> at(n), bt(n), rt(n), id(n);
for (int i = 0; i < n; i++) {
id[i] = i + 1;
cout << "P" << i + 1 << " Arrival Time: ";
cin >> at[i];
cout << "P" << i + 1 << " Burst Time: ";
cin >> bt[i];
rt[i] = bt[i];
}
int complete = 0, time = 0;
double total_wt = 0, total_tat = 0;
vector<int> ct(n), wt(n), tat(n);
cout << "\nGantt Chart:\n";
int prev = -1;
while (complete < n) {
int idx = -1;
int mn = INT_MAX;
for (int i = 0; i < n; i++) {
if (at[i] <= time && rt[i] > 0 && rt[i] < mn) {
mn = rt[i];
idx = i;
}
}
// Idle state
if (idx == -1) {
cout << time << " Idle ";
time++;
prev = -1;
continue;
}
// print only when process changes (clean Gantt)
if (prev != idx) {
cout << time << " P" << id[idx] << " ";
}
rt[idx]--;
time++;
prev = idx;
if (rt[idx] == 0) {
complete++;
ct[idx] = time;
tat[idx] = ct[idx] - at[idx];
wt[idx] = tat[idx] - bt[idx];
total_wt += wt[idx];
total_tat += tat[idx];
}
}
cout << time << "\n\n";
// Table Output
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