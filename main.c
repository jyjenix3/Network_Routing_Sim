#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 10
#define MAX_PACKETS 100

int graph[MAX][MAX];
int failedCost[MAX][MAX];
int n = 0;

struct Packet {
    int id;
    int src;
    int dest;
    int priority;
};

struct Packet packets[MAX_PACKETS];
int packetCount = 0;
void loadGraph() {
    int i, j;

    FILE *file = fopen("t.txt", "r");

    if (file == NULL) {
        printf("File could not be opened!\n");
        return;
    }
    fscanf(file, "%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid network data!\n");
        fclose(file);
        n = 0;
        return;
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            fscanf(file, "%d", &graph[i][j]);
        }
    }

    fclose(file);
}


void saveGraph() {
    int i, j;

    if (n == 0) {
        printf("No network available to save!\n");
        return;
    }

    FILE *file = fopen("t.txt", "w");

    if (file == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    fprintf(file, "%d\n", n);

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            fprintf(file, "%d ", graph[i][j]);
        }

        fprintf(file, "\n");
    }

    fclose(file);

    printf("Network saved successfully!\n");
}

void addLink() {
    int r1, r2, cost;

    printf("Enter first router: ");
    scanf("%d", &r1);

    printf("Enter second router: ");
    scanf("%d", &r2);

    printf("Enter link cost: ");
    scanf("%d", &cost);

    if (r1 < 1 || r1 > n || r2 < 1 || r2 > n) {
        printf("Invalid router number!\n");
        return;
    }

    if (r1 == r2 || cost <= 0) {
        printf("Invalid link information!\n");
        return;
    }

    graph[r1 - 1][r2 - 1] = cost;
    graph[r2 - 1][r1 - 1] = cost;

    printf("Network link updated successfully!\n");

    saveGraph();
}
void displayGraph() {
    int i, j;

    if (n == 0) {
        printf("No network available!\n");
        return;
    }

    printf("\nNetwork Adjacency Matrix:\n\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%5d", graph[i][j]);
        }
        printf("\n");
    }
}
void addPacket() {
    int count, i;

    if (n == 0) {
        printf("Network is not available!\n");
        return;
    }

    printf("How many packets do you want to add? ");
    scanf("%d", &count);

    if (count <= 0 || packetCount + count > MAX_PACKETS) {
        printf("Invalid packet count!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        packets[packetCount].id = packetCount + 1;

        printf("\nEnter source router: ");
        scanf("%d", &packets[packetCount].src);

        printf("Enter destination router: ");
        scanf("%d", &packets[packetCount].dest);

        printf("Enter packet priority: ");
        scanf("%d", &packets[packetCount].priority);

        if (packets[packetCount].src < 1 ||
            packets[packetCount].src > n ||
            packets[packetCount].dest < 1 ||
            packets[packetCount].dest > n ||
            packets[packetCount].src == packets[packetCount].dest ||
            packets[packetCount].priority < 1) {

            printf("Invalid packet information!\n");
            continue;
        }

        packetCount++;
        printf("Packet added successfully!\n");
    }
}

void merge(struct Packet arr[], int left, int mid, int right) {
    struct Packet temp[MAX_PACKETS];
    int i = left, j = mid + 1, k = left;

    while (i <= mid && j <= right) {
        if (arr[i].priority >= arr[j].priority) {
            temp[k] = arr[i];
            i++;
        }
        else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= mid) {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= right) {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}
void mergeSort(struct Packet arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

void dijkstra(int src, int dest, int finalPath[], int *finalCost) {
    int dist[MAX], visited[MAX], reached[MAX], parent[MAX];
    int i, j, min, u;

    for (i = 0; i < n; i++) {
        dist[i] = 0;
        visited[i] = 0;
        reached[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;
    reached[src] = 1;

    for (i = 0; i < n; i++) {
        min = 0;
        u = -1;

        for (j = 0; j < n; j++) {
            if (!visited[j] && reached[j] &&
                (u == -1 || dist[j] < min)) {
                min = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (j = 0; j < n; j++) {
            if (graph[u][j] > 0 && !visited[j]) {
                int newCost = dist[u] + graph[u][j];

                if (!reached[j] || newCost < dist[j]) {
                    dist[j] = newCost;
                    reached[j] = 1;
                    parent[j] = u;
                }
            }
        }
    }

    if (!reached[dest]) {
        *finalCost = -1;
        finalPath[0] = -1;
        return;
    }

    *finalCost = dist[dest];

    int path[MAX], count = 0;

    for (i = dest; i != -1; i = parent[i]) {
        path[count++] = i;
    }

    for (i = 0; i < count; i++) {
        finalPath[i] = path[count - i - 1];
    }

    finalPath[count] = -1;
}
struct Log {
    int packetID;
    int src;
    int dest;
    int priority;
    int status;
    int cost;
    int path[MAX];
    struct Log *next;
};

struct Log *logHead = NULL;
void addLog(int id, int src, int dest, int priority,
            int status, int cost, int path[]) {

    struct Log *newLog = malloc(sizeof(struct Log));

    if (newLog == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newLog->packetID = id;
    newLog->src = src;
    newLog->dest = dest;
    newLog->priority = priority;
    newLog->status = status;
    newLog->cost = cost;

    int i;

    for (i = 0; path[i] != -1 && i < MAX; i++) {
        newLog->path[i] = path[i];
    }

    newLog->path[i] = -1;
    newLog->next = NULL;

    if (logHead == NULL) {
        logHead = newLog;
    }
    else {
        struct Log *temp = logHead;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newLog;
    }
}
void scheduleAndTransmit() {
    int i, path[MAX], cost;

    if (packetCount == 0) {
        printf("No packets available!\n");
        return;
    }

    mergeSort(packets, 0, packetCount - 1);

    printf("\n========== PACKET TRANSMISSION ==========\n");

    for (i = 0; i < packetCount; i++) {

        printf("\nPacket ID: %d", packets[i].id);
        printf("\nPriority: %d", packets[i].priority);

        dijkstra(packets[i].src - 1, packets[i].dest - 1,
                 path, &cost);

        if (cost == -1) {
            printf("\nNo route available! Transmission failed.");

            addLog(packets[i].id, packets[i].src,
                   packets[i].dest, packets[i].priority,
                   0, -1, path);
        }
        else {
            printf("\nRoute: ");

            for (int j = 0; path[j] != -1; j++) {
                printf("%d", path[j] + 1);

                if (path[j + 1] != -1) {
                    printf(" -> ");
                }
            }

            printf("\nTotal Cost: %d", cost);
            printf("\nPacket transmitted successfully!\n");

            addLog(packets[i].id, packets[i].src,
                   packets[i].dest, packets[i].priority,
                   1, cost, path);
        }
    }

    packetCount = 0;
}

void simulateLinkFailure() {
    int r1, r2;

    if (n == 0) {
        printf("Network is not available!\n");
        return;
    }

    printf("Enter first router: ");
    scanf("%d", &r1);

    printf("Enter second router: ");
    scanf("%d", &r2);

    if (r1 < 1 || r1 > n || r2 < 1 || r2 > n || r1 == r2) {
        printf("Invalid router number!\n");
        return;
    }

    if (graph[r1 - 1][r2 - 1] == 0) {
        printf("No active link exists between these routers!\n");
        return;
    }

    failedCost[r1 - 1][r2 - 1] = graph[r1 - 1][r2 - 1];
    failedCost[r2 - 1][r1 - 1] = graph[r2 - 1][r1 - 1];

    graph[r1 - 1][r2 - 1] = 0;
    graph[r2 - 1][r1 - 1] = 0;

    printf("Link failure simulated successfully!\n");

    saveGraph();
}
void restoreLink() {
    int r1, r2;

    if (n == 0) {
        printf("Network is not available!\n");
        return;
    }

    printf("Enter first router: ");
    scanf("%d", &r1);

    printf("Enter second router: ");
    scanf("%d", &r2);

    if (r1 < 1 || r1 > n || r2 < 1 || r2 > n || r1 == r2) {
        printf("Invalid router number!\n");
        return;
    }

    if (failedCost[r1 - 1][r2 - 1] == 0) {
        printf("No failed link found between these routers!\n");
        return;
    }

    graph[r1 - 1][r2 - 1] = failedCost[r1 - 1][r2 - 1];
    graph[r2 - 1][r1 - 1] = failedCost[r2 - 1][r1 - 1];

    failedCost[r1 - 1][r2 - 1] = 0;
    failedCost[r2 - 1][r1 - 1] = 0;

    printf("Network link restored successfully!\n");

    saveGraph();
}
void displayRoutingTable() {
    int i, j;
    int path[MAX], cost;

    if (n == 0) {
        printf("Network is not available!\n");
        return;
    }

    printf("\n========== ROUTING TABLE ==========\n");
    printf("%-10s %-12s %-12s %-10s\n",
           "Source", "Destination", "Next Hop", "Cost");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {

            if (i == j)
                continue;

            dijkstra(i, j, path, &cost);

            if (cost == -1) {
                printf("%-10d %-12d %-12s %-10s\n",
                       i + 1, j + 1, "No Route", "-");
            }
            else {
                printf("%-10d %-12d %-12d %-10d\n",
                       i + 1, j + 1, path[1] + 1, cost);
            }
        }
    }
}
void displayPacketLogs() {
    struct Log *temp = logHead;

    if (logHead == NULL) {
        printf("\nNo packet logs available!\n");
        return;
    }

    printf("\n========== PACKET LOGS ==========\n");

    while (temp != NULL) {

        printf("\nPacket ID: %d", temp->packetID);
        printf("\nSource: %d", temp->src);
        printf("\nDestination: %d", temp->dest);
        printf("\nPriority: %d", temp->priority);

        if (temp->status == 1) {
            printf("\nStatus: Successful");
            printf("\nRoute: ");

            for (int i = 0; temp->path[i] != -1; i++) {
                printf("%d", temp->path[i] + 1);

                if (temp->path[i + 1] != -1) {
                    printf(" -> ");
                }
            }

            printf("\nTotal Cost: %d", temp->cost);
        }
        else {
            printf("\nStatus: Failed");
            printf("\nRoute: Not Available");
        }

        printf("\n--------------------------------");

        temp = temp->next;
    }
}
void networkPerformanceReport() {
    struct Log *temp = logHead;

    int total = 0;
    int successful = 0;
    int failed = 0;
    int totalCost = 0;

    while (temp != NULL) {
        total++;

        if (temp->status == 1) {
            successful++;
            totalCost += temp->cost;
        }
        else {
            failed++;
        }

        temp = temp->next;
    }

    printf("\n========== NETWORK PERFORMANCE REPORT ==========\n");

    printf("Total Packets Transmitted: %d\n", total);
    printf("Successful Packets: %d\n", successful);
    printf("Failed Packets: %d\n", failed);

    if (successful > 0) {
        printf("Average Transmission Cost: %.2f\n",
               (float)totalCost / successful);
    }
    else {
        printf("Average Transmission Cost: Not Available\n");
    }
}
// Main Function
int main() {
    int choice;
loadGraph();
    while (1) {
        printf("\n========================================\n");
        printf("    ADAPTIVE NETWORK ROUTING SIMULATOR\n");
        printf("========================================\n");

        printf("1. Add / Update Network Link\n");
        printf("2. Display Network Graph\n");
        printf("3. Add Packets\n");
        printf("4. Schedule and Transmit Packets\n");
        printf("5. Simulate Link Failure\n");
        printf("6. Restore Network Link\n");
        printf("7. Display Routing Table\n");
        printf("8. View Packet Logs\n");
        printf("9. Network Performance Report\n");
        printf("10. Exit\n");

        printf("========================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");

            while (getchar() != '\n');

            continue;
        }

        switch (choice) {
            case 1:
                addLink();
                break;

            case 2:
                displayGraph();
                break;

            case 3:
                addPacket();
                break;

            case 4:
                scheduleAndTransmit();
                break;

            case 5:
                simulateLinkFailure();
                break;

            case 6:
               restoreLink();
                break;

            case 7:
                 displayRoutingTable();
                break;

            case 8:
                displayPacketLogs();
                break;

            case 9:
                networkPerformanceReport();
                break;

            case 10:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
return 0;
}
