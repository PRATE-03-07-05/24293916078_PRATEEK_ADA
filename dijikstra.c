#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAXV 1000        // Max number of vertices
#define MAXE 200000      // Max number of edges
#define INF INT_MAX

/************** ADJACENCY LIST FOR DIJKSTRA **************/

typedef struct EdgeNode {
    int v;              // neighbour
    int w;              // weight
    struct EdgeNode *next;
} EdgeNode;

EdgeNode *adj[MAXV];    // adjacency list

/************** EDGE LIST FOR BELLMAN-FORD **************/

typedef struct {
    int u, v, w;
} EdgeBF;

EdgeBF edges[MAXE];
int Ecount = 0;

/************** MIN-HEAP / PRIORITY QUEUE **************/

typedef struct {
    int v;
    int dist;
} HeapNode;

HeapNode heap[MAXE + MAXV + 5];
int heapSize = 0;

void heap_swap(int i, int j) {
    HeapNode temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

void heap_push(int v, int dist) {
    heapSize++;
    heap[heapSize].v = v;
    heap[heapSize].dist = dist;

    int i = heapSize;
    while (i > 1) {
        int parent = i / 2;
        if (heap[parent].dist <= heap[i].dist) break;
        heap_swap(parent, i);
        i = parent;
    }
}

int heap_empty() {
    return heapSize == 0;
}

HeapNode heap_pop() {
    HeapNode root = heap[1];
    heap[1] = heap[heapSize];
    heapSize--;

    int i = 1;
    while (1) {
        int left = 2 * i;
        int right = 2 * i + 1;
        int smallest = i;

        if (left <= heapSize && heap[left].dist < heap[smallest].dist)
            smallest = left;
        if (right <= heapSize && heap[right].dist < heap[smallest].dist)
            smallest = right;

        if (smallest == i) break;
        heap_swap(i, smallest);
        i = smallest;
    }
    return root;
}

void heap_clear() {
    heapSize = 0;
}

/************** GRAPH UTILS **************/

void add_edge(int u, int v, int w) {
    // For adjacency list (for Dijkstra)
    EdgeNode *node = (EdgeNode *)malloc(sizeof(EdgeNode));
    node->v = v;
    node->w = w;
    node->next = adj[u];
    adj[u] = node;

    // For Bellman-Ford edge list
    if (Ecount < MAXE) {
        edges[Ecount].u = u;
        edges[Ecount].v = v;
        edges[Ecount].w = w;
        Ecount++;
    }
}

/************** DIJKSTRA: ARRAY / LINEAR SEARCH VERSION **************/

void dijkstra_array(int V, int src, int dist[]) {
    int visited[MAXV] = {0};

    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        int minDist = INF;

        // Linear search for unvisited vertex with smallest distance
        for (int i = 0; i < V; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1) break; // remaining vertices are unreachable

        visited[u] = 1;

        // Relax all neighbors
        EdgeNode *cur = adj[u];
        while (cur != NULL) {
            int v = cur->v;
            int w = cur->w;
            if (!visited[v] && dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
            cur = cur->next;
        }
    }
}

/************** DIJKSTRA: MIN-HEAP / PRIORITY QUEUE VERSION **************/

void dijkstra_heap(int V, int src, int dist[]) {
    int visited[MAXV] = {0};

    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[src] = 0;

    heap_clear();
    heap_push(src, 0);

    while (!heap_empty()) {
        HeapNode top = heap_pop();
        int u = top.v;
        int d = top.dist;

        if (visited[u]) continue;
        visited[u] = 1;

        if (d > dist[u]) continue; // outdated entry

        EdgeNode *cur = adj[u];
        while (cur != NULL) {
            int v = cur->v;
            int w = cur->w;
            if (!visited[v] && dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                heap_push(v, dist[v]);
            }
            cur = cur->next;
        }
    }
}

/************** BELLMAN–FORD ALGORITHM **************/

// Returns 1 if no negative cycle reachable from src, 0 otherwise
int bellman_ford(int V, int src, int dist[]) {
    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[src] = 0;

    // Relax edges V-1 times
    for (int i = 1; i <= V - 1; i++) {
        int changed = 0;
        for (int j = 0; j < Ecount; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = 1;
            }
        }
        if (!changed) break; // No further update ⇒ can stop early
    }

    // Check for negative weight cycle
    for (int j = 0; j < Ecount; j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            return 0; // negative cycle detected
        }
    }
    return 1;
}

/************** MAIN: CONNECTED RANDOM GRAPH + PERFORMANCE **************/

int main() {
    int V, E;

    printf("Enter number of vertices (V, max %d): ", MAXV);
    scanf("%d", &V);
    printf("Enter number of edges (E, max %d): ", MAXE);
    scanf("%d", &E);

    if (V <= 0 || V > MAXV || E < 0 || E > MAXE) {
        printf("Invalid V or E.\n");
        return 0;
    }

    // To make graph connected from vertex 0, we need at least V-1 edges
    if (E < V - 1) {
        printf("E is too small to keep graph connected. Setting E = %d\n", V - 1);
        E = V - 1;
    }

    // Initialize adjacency list
    for (int i = 0; i < V; i++)
        adj[i] = NULL;
    Ecount = 0;

    // Seed for randomness
    srand((unsigned int)time(NULL));

    /***** Step 1: Build a spanning tree from vertex 0 *****/
    // For each vertex i (1..V-1), connect it from a random previous vertex [0..i-1]
    for (int i = 1; i < V; i++) {
        int parent = rand() % i;      // from 0 to i-1
        int w = (rand() % 10) + 1;    // weight 1..10
        add_edge(parent, i, w);       // directed edge parent -> i
    }
    // Now we already used (V-1) edges
    int currentEdges = V - 1;

    /***** Step 2: Add remaining random edges *****/
    while (currentEdges < E) {
        int u = rand() % V;
        int v = rand() % V;
        if (v == u) continue;                 // avoid self-loop (optional)
        int w = (rand() % 10) + 1;
        add_edge(u, v, w);
        currentEdges++;
    }

    printf("\nConnected random graph generated (directed, reachable from 0):\n");
    printf("Showing at most first 50 edges:\n");
    printf("u\tv\tw\n");
    for (int i = 0; i < Ecount && i < 50; i++) {
        printf("%d\t%d\t%d\n", edges[i].u, edges[i].v, edges[i].w);
    }
    if (Ecount > 50) {
        printf("... (%d more edges not shown)\n", Ecount - 50);
    }

    int src;
    printf("\nEnter source vertex (0 to %d): ", V - 1);
    scanf("%d", &src);
    if (src < 0 || src >= V) {
        printf("Invalid source.\n");
        return 0;
    }

    int dist_array[MAXV];
    int dist_heap[MAXV];
    int dist_bf[MAXV];

    clock_t start, end;
    double time_array = 0.0, time_heap = 0.0, time_bf = 0.0;
    int runs = 100;   // run each algo this many times
    int ok = 1;

    /***** 9.1 DIJKSTRA USING ARRAY / LINEAR SEARCH (AVERAGED) *****/
    for (int k = 0; k < runs; k++) {
        start = clock();
        dijkstra_array(V, src, dist_array);
        end = clock();
        time_array += (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
    }
    time_array /= runs;   // average time in ms

    /***** 9.1 DIJKSTRA USING MIN-HEAP / PRIORITY QUEUE (AVERAGED) *****/
    for (int k = 0; k < runs; k++) {
        start = clock();
        dijkstra_heap(V, src, dist_heap);
        end = clock();
        time_heap += (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
    }
    time_heap /= runs;    // average time in ms

    /***** 9.2 BELLMAN–FORD FOR SAME GRAPH (AVERAGED) *****/
    for (int k = 0; k < runs; k++) {
        start = clock();
        ok = bellman_ford(V, src, dist_bf);
        end = clock();
        time_bf += (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
    }
    time_bf /= runs;      // average time in ms

    printf("\n===== Shortest distances from source %d (one run) =====\n", src);
    printf("Vertex\tDijkstra(Array)\tDijkstra(Heap)\tBellman-Ford\n");
    for (int i = 0; i < V; i++) {
        printf("%d\t", i);

        if (dist_array[i] == INF) printf("INF\t\t");
        else printf("%d\t\t", dist_array[i]);

        if (dist_heap[i] == INF) printf("INF\t\t");
        else printf("%d\t\t", dist_heap[i]);

        if (dist_bf[i] == INF) printf("INF\n");
        else printf("%d\n", dist_bf[i]);
    }

    printf("\n===== Average time over %d runs (same graph, same source) =====\n", runs);
    printf("Dijkstra with Array        : %.6f ms\n", time_array);
    printf("Dijkstra with Min-Heap/PQ  : %.6f ms\n", time_heap);
    if (ok)
        printf("Bellman-Ford (no neg cycle): %.6f ms\n", time_bf);
    else
        printf("Bellman-Ford: Negative cycle detected (avg time: %.6f ms)\n", time_bf);

    return 0;
}


