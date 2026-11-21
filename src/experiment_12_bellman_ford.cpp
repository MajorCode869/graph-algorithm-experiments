// Bellman-Ford repeatedly asks whether taking one more road improves a route.
// Worked examples: docs/walkthroughs/12_bellman_ford.md
#include <iostream>
using namespace std;

// Fixed array capacities; loops use the actual input counts, not these limits.
const int MAX_VERTICES = 100;
const int MAX_EDGES = 10000;
// 1LL << 60 is 2^60 as a long long: a large marker for "no known route".
const long long INF = 1LL << 60;
// The same index i describes one directed edge: src[i] -> dest[i].
// Vertex IDs are whole numbers, so int is sufficient.
int src[MAX_EDGES], dest[MAX_EDGES];
// Signed long long supports negative weights and larger route-cost sums.
long long weight[MAX_EDGES];

// void: this function prints the result rather than returning a value.
void bellman_ford(int vertices, int edges, int source) {
    // Best known TOTAL cost from source to each vertex, not a single edge cost.
    long long distance[MAX_VERTICES];
    // Previous vertex on the chosen route; stores a vertex ID, not a cost.
    int predecessor[MAX_VERTICES];
    for (int v = 0; v < vertices; v++) {
        // Unknown cost is INF, not zero: we have not found a route yet.
        distance[v] = INF;
        // -1 means "no predecessor"; 0 would name a real vertex.
        predecessor[v] = -1;
    }
    // Staying at the source costs zero and needs no predecessor.
    distance[source] = 0;

    // Without a reachable negative cycle, a cheapest route needs at most V-1
    // edges. Run passes 1 through V-1, even if an earlier pass changes nothing.
    for (int pass = 1; pass < vertices; pass++) {
        // One pass examines ALL edges in input order, using indexes 0..E-1.
        for (int i = 0; i < edges; i++) {
            int u = src[i], v = dest[i];
            // Both must hold: u is reachable AND going through u is cheaper.
            // The INF guard avoids inventing a route from an unknown cost.
            // Strict < keeps the existing route when costs are equal.
            if (distance[u] != INF && distance[u] + weight[i] < distance[v]) {
                // Relaxation: replace the price and record who provided it.
                distance[v] = distance[u] + weight[i];
                predecessor[v] = u;
            }
            // Later edges in this pass can use these updated distances.
        }
    }
    // After V-1 passes, any further improvement proves a reachable negative cycle.
    // Only CHECK here; do not update. Unreachable cycles fail the INF guard.
    for (int i = 0; i < edges; i++) {
        if (distance[src[i]] != INF && distance[src[i]] + weight[i] < distance[dest[i]]) {
            cout << "Negative-weight cycle reachable from source.\n";
            // Stop before presenting temporary costs as final shortest distances.
            return;
        }
    }

    cout << "Vertex  Distance from Source  Predecessor\n";
    for (int v = 0; v < vertices; v++) {
        cout << v << "  ";
        // INF still means no route from this source; it is not a numeric answer.
        if (distance[v] == INF) cout << "INF (Unreachable)";
        else cout << distance[v];
        cout << "  " << predecessor[v] << '\n';
    }
    cout << "No negative-weight cycle is reachable from the source.\n";
}

int main() {
    // Counts and source ID are integers; input fills them before use.
    int vertices, edges, source;
    // Input: V E, E directed edges (u v weight), then the source vertex.
    // !(cin >> ...) detects failed input; || rejects any invalid size.
    // Capacity checks keep later array accesses within the allocated storage.
    if (!(cin >> vertices >> edges) || vertices < 1 || vertices > MAX_VERTICES ||
        edges < 0 || edges > MAX_EDGES) {
        cerr << "Invalid graph size. See README.\n";
        // cerr reports an error; returning 1 signals that the program failed.
        return 1;
    }
    for (int i = 0; i < edges; i++) {
        // Endpoints must be IDs 0..V-1; weights stay within the lab's bounds.
        // This is a directed edge: no reverse edge is added automatically.
        if (!(cin >> src[i] >> dest[i] >> weight[i]) ||
            src[i] < 0 || src[i] >= vertices || dest[i] < 0 || dest[i] >= vertices ||
            weight[i] < -1000000 || weight[i] > 1000000) {
            cerr << "Invalid edge.\n";
            return 1;
        }
    }
    // Validate before using source as an index in distance[source].
    if (!(cin >> source) || source < 0 || source >= vertices) {
        cerr << "Invalid source vertex.\n";
        return 1;
    }
    bellman_ford(vertices, edges, source);
}
