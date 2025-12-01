#include <stdio.h> #include <stdbool.h> #define MAX 10
// Function to calculate the Need matrix
void calculateNeed(int need[MAX][MAX], int max[MAX][MAX], int allocation[MAX][MAX], int n, int m) {
for (int i = 0; i < n; i++) { for (int j = 0; j < m; j++) {
need[i][j] = max[i][j] - allocation[i][j];
}
}
}


// Function to check if the system is in a safe state
bool isSafe(int n, int m, int available[], int max[MAX][MAX], int allocation[MAX][MAX]) { int need[MAX][MAX], work[MAX], safeSeq[MAX];
bool finish[MAX] = {false};


calculateNeed(need, max, allocation, n, m);

for (int i = 0; i < m; i++) { work[i] = available[i];
}


int count = 0; while (count < n) {
bool found = false;


for (int i = 0; i < n; i++) { if (!finish[i]) {
bool canAllocate = true; for (int j = 0; j < m; j++) {
if (need[i][j] > work[j]) { canAllocate = false; break;
}
}


if (canAllocate) {
for (int j = 0; j < m; j++) { work[j] += allocation[i][j];
}
safeSeq[count++] = i; finish[i] = true;
found = true;
}
}
}

if (!found) { return false;
}
}


printf("Safe Sequence: "); for (int i = 0; i < n; i++) {
printf("%d ", safeSeq[i]);
}
printf("\n");


return true;
}


// Function to handle resource requests
bool requestResource(int n, int m, int available[], int max[MAX][MAX], int allocation[MAX][MAX], int process, int request[]) {
int need[MAX][MAX]; calculateNeed(need, max, allocation, n, m);

for (int i = 0; i < m; i++) {
if (request[i] > need[process][i] || request[i] > available[i]) { return false;
}
available[i] -= request[i]; allocation[process][i] += request[i]; need[process][i] -= request[i];
}


if (isSafe(n, m, available, max, allocation)) {

return true;
}


// Rollback in case of unsafe state for (int i = 0; i < m; i++) {
available[i] += request[i]; allocation[process][i] -= request[i];
}


return false;
}


int main() {
int n, m, allocation[MAX][MAX], max[MAX][MAX], available[MAX];


printf("Enter number of processes and resources: "); scanf("%d %d", &n, &m);

printf("Enter Allocation Matrix:\n"); for (int i = 0; i < n; i++) {
for (int j = 0; j < m; j++) { scanf("%d", &allocation[i][j]);
}
}


printf("Enter Maximum Matrix:\n"); for (int i = 0; i < n; i++) {
for (int j = 0; j < m; j++) { scanf("%d", &max[i][j]);

}
}


printf("Enter Available Resources: "); for (int i = 0; i < m; i++) {
scanf("%d", &available[i]);
}


if (isSafe(n, m, available, max, allocation)) { printf("Enter process number for resource request: "); int process, request[MAX];
scanf("%d", &process);


printf("Enter Request Vector: "); for (int i = 0; i < m; i++) {
scanf("%d", &request[i]);
}


if (requestResource(n, m, available, max, allocation, process, request)) { printf("Request Granted\n");
} else {
printf("Request Denied\n");
}
} else {
printf("System is in an unsafe state.\n");
}


return 0;
}
