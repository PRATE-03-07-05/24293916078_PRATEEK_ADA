#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node *next;
};

struct Node* createNode(int v) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

// Function to add edge in adjacency list (undirected)
void addEdgeList(struct Node **adjList, int u, int v) {
    // u -> v
    struct Node *newNode = createNode(v);
    newNode->next = adjList[u];
    adjList[u] = newNode;

    // for undirected graph also add v -> u
    newNode = createNode(u);
    newNode->next = adjList[v];
    adjList[v] = newNode;
}

// Function to add edge in adjacency matrix (undirected)
void addEdgeMatrix(int **adjMat, int u, int v) {
    adjMat[u][v] = 1;
    adjMat[v][u] = 1; // for undirected graph
}

// Print adjacency matrix
void printAdjacencyMatrix(int **adjMat, int n) {
    int i, j;
    printf("\nAdjacency Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", adjMat[i][j]);
        }
        printf("\n");
    }
}

// Print adjacency list
void printAdjacencyList(struct Node **adjList, int n) {
    int i;
    printf("\nAdjacency List:\n");
    for (i = 0; i < n; i++) {
        struct Node *temp = adjList[i];
        printf("%d -> ", i);
        while (temp != NULL) {
            printf("%d ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}

// DFS utility (recursive)
void dfsUtil(int v, int visited[], struct Node **adjList) {
    visited[v] = 1;
    printf("%d ", v);

    struct Node *temp = adjList[v];
    while (temp != NULL) {
        int u = temp->vertex;
        if (!visited[u]) {
            dfsUtil(u, visited, adjList);
        }
        temp = temp->next;
    }
}

// DFS from a given starting node
void DFS(int start, int n, struct Node **adjList) {
    int *visited = (int*)calloc(n, sizeof(int));
    printf("\nDFS traversal starting from %d: ", start);
    dfsUtil(start, visited, adjList);
    printf("\n");
    free(visited);
}

// BFS from a given starting node (using adjacency list)
void BFS(int start, int n, struct Node **adjList) {
    int *visited = (int*)calloc(n, sizeof(int));
    int *queue = (int*)malloc(n * sizeof(int));
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS traversal starting from %d: ", start);

    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);

        struct Node *temp = adjList[v];
        while (temp != NULL) {
            int u = temp->vertex;
            if (!visited[u]) {
                visited[u] = 1;
                queue[rear++] = u;
            }
            temp = temp->next;
        }
    }
    printf("\n");

    free(visited);
    free(queue);
}

int main() {
    int n, e;
    int i;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    // Allocate adjacency matrix
    int **adjMat = (int**)malloc(n * sizeof(int*));
    for (i = 0; i < n; i++) {
        adjMat[i] = (int*)calloc(n, sizeof(int)); // initialize with 0
    }

    // Allocate adjacency list
    struct Node **adjList = (struct Node**)calloc(n, sizeof(struct Node*));

    printf("\nEnter edges (u v) with vertices in range 0 to %d:\n", n - 1);
    for (i = 0; i < e; i++) {
        int u, v;
        printf("Edge %d: ", i + 1);
        scanf("%d %d", &u, &v);

        if (u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge! Please enter vertices between 0 and %d.\n", n - 1);
            i--;
            continue;
        }

        addEdgeMatrix(adjMat, u, v);      // For adjacency matrix
        addEdgeList(adjList, u, v);       // For adjacency list
    }

    // Print both representations
    printAdjacencyMatrix(adjMat, n);
    printAdjacencyList(adjList, n);

    int start;
    printf("\nEnter starting vertex for BFS and DFS: ");
    scanf("%d", &start);

    if (start < 0 || start >= n) {
        printf("Invalid starting vertex!\n");
    } else {
        // 8.2 BFS from given starting node
        BFS(start, n, adjList);

        // 8.3 DFS from given starting node
        DFS(start, n, adjList);
    }

    // Free matrix
    for (i = 0; i < n; i++) {
        free(adjMat[i]);
    }
    free(adjMat);

    // Free adjacency list
    for (i = 0; i < n; i++) {
        struct Node *temp = adjList[i];
        while (temp != NULL) {
            struct Node *del = temp;
            temp = temp->next;
            free(del);
        }
    }
    free(adjList);

    return 0;
}
