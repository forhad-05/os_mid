#include <bits/stdc++.h>
using namespace std;
int main() {
int n;
cout << "Enter number of processes: ";
cin >> n;
vector<int> at(n), bt(n), id(n);
vector<bool> done(n, false);
for (int i = 0; i < n; i++) {
id[i] = i + 1;
cout << "P" << i + 1 << " Arrival Time: ";
cin >> at[i];
cout << "P" << i + 1 << " Burst Time: ";
cin >> bt[i];
}
int time = 0, completed = 0;
double total_wt = 0, total_tat = 0;
vector<int> ct(n), wt(n), tat(n);
cout << "\nGantt Chart:\n";
while (completed < n) {
int idx = -1;
int mn = INT_MAX;
for (int i = 0; i < n; i++) {
if (!done[i] && at[i] <= time && bt[i] < mn) {
mn = bt[i];
idx = i;
}
}
// Idle condition
if (idx == -1) {
cout << time << " Idle ";
time++;
continue;
}
cout << time << " P" << id[idx] << " ";
wt[idx] = time - at[idx];
time += bt[idx];
ct[idx] = time;
tat[idx] = ct[idx] - at[idx];
total_wt += wt[idx];
total_tat += tat[idx];
done[idx] = true;
completed++;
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
// decimal precision
cout << fixed << setprecision(2);
cout << "\nAverage WT: " << total_wt / n << endl;
cout << "Average TAT: " << total_tat / n << endl;
return 0;
}