#include <stdio.h>
#define MAXV 100
#define MAXE 1000

typedef struct {
    int u, v, w;
} Edge;

Edge edges[MAXE];
int parent[MAXV];

int find_set(int x) {
    if (parent[x] == x) return x;
    return parent[x] = find_set(parent[x]); // basic path compression (still simple)
}

void union_set(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) parent[b] = a;
}

/* Bubble sort edges by weight (keeps code basic and understandable) */
void sortEdges(Edge e[], int E) {
    for (int i = 0; i < E - 1; i++)
        for (int j = 0; j < E - 1 - i; j++)
            if (e[j].w > e[j + 1].w) {
                Edge t = e[j]; e[j] = e[j + 1]; e[j + 1] = t;
            }
}

int main() {
    int V, E;
    printf("Enter V E: ");
    scanf("%d %d", &V, &E);

    printf("Enter edges (u v w) with vertices 0..V-1:\n");
    for (int i = 0; i < E; i++) scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);

    for (int i = 0; i < V; i++) parent[i] = i;

    sortEdges(edges, E);

    int count = 0, totalW = 0;
    printf("Edges in MST (Kruskal):\n");
    for (int i = 0; i < E && count < V - 1; i++) {
        int u = edges[i].u, v = edges[i].v;
        if (find_set(u) != find_set(v)) {
            printf("%d -- %d  (w = %d)\n", u, v, edges[i].w);
            union_set(u, v);
            totalW += edges[i].w;
            count++;
        }
    }
    printf("Total weight of MST = %d\n", totalW);
    return 0;
}
