#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
int n;
cout << "Number of Processes, n: ";
cin >> n;
vector<int> a(n+5), b(n+5), id(n+5);
for (int i = 0; i < n; i++) {
cout << "Enter the burst time of P" << i+1 << ": ";
cin >> b[i];
cout << "Enter the arrival time of P" << i+1 << ": ";
cin >> a[i];
id[i] = i;
}
// Sort by arrival time (FCFS)
for (int i = 0; i < n - 1; i++) {
for (int j = i + 1; j < n; j++) {
if (a[i] > a[j]) {
swap(a[i], a[j]);
swap(b[i], b[j]);
swap(id[i], id[j]);
}
}
}
vector<int> wt(n), tat(n), ct(n);
double wts = 0.0, tats = 0.0;
int currentTime = 0;
cout << "\nGantt Chart\n";
for (int i = 0; i < n; i++) {
if (currentTime < a[i]) {
currentTime = a[i];
}
cout << currentTime << " P" << id[i] + 1 << " ";
currentTime += b[i];
ct[i] = currentTime; // Completion Time
tat[i] = ct[i] - a[i]; // TAT = CT - AT
wt[i] = tat[i] - b[i]; // WT = TAT - BT
wts += wt[i];
tats += tat[i];
}
cout << currentTime << endl << endl;
for (int i = 0; i < n; i++) {
cout << "Process: P" << id[i] + 1
<< " | Completion time: " << ct[i]
<< " | Waiting time: " << wt[i]
<< " | Turnaround time: " << tat[i]
<< endl;
}
cout << "\nAverage waiting time: " << wts / n << endl;
cout << "Average turnaround time: " << tats / n << endl;
return 0;
}