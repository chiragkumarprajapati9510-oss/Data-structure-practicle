#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];
int n;

// ---------- Queue (BFS mate) ----------
int queue[MAX];
int front = -1, rear = -1;

void enqueue(int v) {
    if (front == -1)
        front = 0;
    queue[++rear] = v;
}

int dequeue() {
    int v = queue[front++];
    if (front > rear)
        front = rear = -1;
    return v;
}

int isQueueEmpty() {
    return (front == -1);
}

void resetVisited() {
    int i;
    for (i = 0; i < n; i++)
        visited[i] = 0;
}

// ---------- BFS ----------
void BFS(int start) {
    int i, v;

    resetVisited();
    front = rear = -1;

    visited[start] = 1;
    enqueue(start);

    printf("BFS Traversal: ");
    while (!isQueueEmpty()) {
        v = dequeue();
        printf("%d ", v);

        for (i = 0; i < n; i++) {
            if (adj[v][i] == 1 && !visited[i]) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("\n");
}

// ---------- DFS (recursive) ----------
void DFSUtil(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);

    for (i = 0; i < n; i++) {
        if (adj[v][i] == 1 && !visited[i])
            DFSUtil(i);
    }
}

void DFS(int start) {
    resetVisited();
    printf("DFS Traversal: ");
    DFSUtil(start);
    printf("\n");
}

int main() {
    int i, j, edges, u, v, start, choice;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            adj[i][j] = 0;

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (u v) for vertices 0 to %d:\n", n - 1);
    for (i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);
        adj[u][v] = 1;
        adj[v][u] = 1;   // undirected graph
    }

    printf("\nAdjacency Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%d ", adj[i][j]);
        printf("\n");
    }

    do {
        printf("\n===== GRAPH TRAVERSAL MENU =====\n");
        printf("1. BFS\n");
        printf("2. DFS\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter starting vertex: ");
                scanf("%d", &start);
                if (start < 0 || start >= n)
                    printf("Invalid vertex!\n");
                else
                    BFS(start);
                break;
            case 2:
                printf("Enter starting vertex: ");
                scanf("%d", &start);
                if (start < 0 || start >= n)
                    printf("Invalid vertex!\n");
                else
                    DFS(start);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}