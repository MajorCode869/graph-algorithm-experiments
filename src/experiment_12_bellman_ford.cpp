// Bellman-Ford repeatedly asks whether taking one more road improves a route.
#include <iostream>
using namespace std;

const int MAX_VERTICES = 100;
const int MAX_EDGES = 10000;
const long long INF = 1LL << 60;
int src[MAX_EDGES], dest[MAX_EDGES];
long long weight[MAX_EDGES];

void bellman_ford(int vertices, int edges, int source) {
    long long distance[MAX_VERTICES];
    int predecessor[MAX_VERTICES];
    for (int v = 0; v < vertices; v++) {
        distance[v] = INF;
        predecessor[v] = -1;
    }
    distance[source] = 0;

    // A shortest simple path has at most V-1 edges, so V-1 passes suffice.
    for (int pass = 1; pass < vertices; pass++) {
        for (int i = 0; i < edges; i++) {
            int u = src[i], v = dest[i];
            if (distance[u] != INF && distance[u] + weight[i] < distance[v]) {
                distance[v] = distance[u] + weight[i];
                predecessor[v] = u;
            }
        }
    }
    // Do not change distances here. An improvement now reveals a negative cycle.
    for (int i = 0; i < edges; i++) {
        if (distance[src[i]] != INF && distance[src[i]] + weight[i] < distance[dest[i]]) {
            cout << "Negative-weight cycle reachable from source.\n";
            return;
        }
    }

    cout << "Vertex  Distance from Source  Predecessor\n";
    for (int v = 0; v < vertices; v++) {
        cout << v << "  ";
        if (distance[v] == INF) cout << "INF (Unreachable)";
        else cout << distance[v];
        cout << "  " << predecessor[v] << '\n';
    }
    cout << "No negative-weight cycle is reachable from the source.\n";
}

int main() {
    int vertices, edges, source;
    // Input: V E, E directed edges (u v weight), then the source vertex.
    if (!(cin >> vertices >> edges) || vertices < 1 || vertices > MAX_VERTICES ||
        edges < 0 || edges > MAX_EDGES) {
        cerr << "Invalid graph size. See README.\n";
        return 1;
    }
    for (int i = 0; i < edges; i++) {
        if (!(cin >> src[i] >> dest[i] >> weight[i]) ||
            src[i] < 0 || src[i] >= vertices || dest[i] < 0 || dest[i] >= vertices ||
            weight[i] < -1000000 || weight[i] > 1000000) {
            cerr << "Invalid edge.\n";
            return 1;
        }
    }
    if (!(cin >> source) || source < 0 || source >= vertices) {
        cerr << "Invalid source vertex.\n";
        return 1;
    }
    bellman_ford(vertices, edges, source);
}
