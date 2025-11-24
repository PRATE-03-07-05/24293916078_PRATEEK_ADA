#include <stdio.h>
#define MAXV 100
#define INF 1000000000

int main() {
    int V;
    int graph[MAXV][MAXV];

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter adjacency matrix (0 if no edge):\n");
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++) {
            scanf("%d", &graph[i][j]);
            if (i != j && graph[i][j] == 0) graph[i][j] = INF;
        }

    int key[MAXV], parent[MAXV], inMST[MAXV];
    for (int i = 0; i < V; i++) { key[i] = INF; inMST[i] = 0; parent[i] = -1; }

    key[0] = 0; // start from vertex 0

    for (int count = 0; count < V - 1; count++) {
        // pick vertex u not in MST with smallest key
        int min = INF, u = -1;
        for (int v = 0; v < V; v++)
            if (!inMST[v] && key[v] < min) { min = key[v]; u = v; }

        inMST[u] = 1;

        // update keys for neighbours of u
        for (int v = 0; v < V; v++) {
            if (!inMST[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    int totalW = 0;
    printf("Edges in MST (Prim):\n");
    for (int i = 1; i < V; i++) {
        printf("%d -- %d  (w = %d)\n", parent[i], i, graph[i][parent[i]]);
        totalW += graph[i][parent[i]];
    }
    printf("Total weight of MST = %d\n", totalW);
    return 0;
}
