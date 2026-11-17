// Prim grows one connected tree by adding its cheapest outgoing edge.
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

const int MAX_VERTICES = 100;
const long long INF = 1LL << 60; // Far beyond any valid cost in this lab.
long long graph[MAX_VERTICES][MAX_VERTICES];

// Read the word INF or an integer weight. Zero is a real edge weight.
bool read_weight(long long &weight) {
    string token;
    if (!(cin >> token)) return false;
    if (token == "INF") {
        weight = INF;
        return true;
    }
    istringstream number(token);
    char extra;
    return (number >> weight) && !(number >> extra) &&
           weight >= -1000000 && weight <= 1000000;
}

int find_min_key(const long long key[], const bool in_mst[], int vertices) {
    int best = -1;
    long long smallest = INF;
    for (int v = 0; v < vertices; v++) {
        if (!in_mst[v] && key[v] < smallest) {
            smallest = key[v];
            best = v;
        }
    }
    return best; // -1 means no remaining vertex can be reached.
}

void prim(int vertices, int start) {
    long long key[MAX_VERTICES];
    int parent[MAX_VERTICES];
    bool in_mst[MAX_VERTICES] = {};
    for (int v = 0; v < vertices; v++) {
        key[v] = INF;
        parent[v] = -1;
    }
    key[start] = 0;

    for (int step = 0; step < vertices; step++) {
        int u = find_min_key(key, in_mst, vertices);
        if (u == -1) {
            cout << "Graph is disconnected; no spanning tree exists.\n";
            return;
        }
        in_mst[u] = true;
        for (int v = 0; v < vertices; v++) {
            // key[v] is one cable's cost, not the whole distance from start.
            if (!in_mst[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    long long total = 0;
    cout << "MST Edges:\nEdge  Weight\n";
    for (int v = 0; v < vertices; v++) {
        if (v != start) {
            cout << parent[v] << " - " << v << "  " << key[v] << '\n';
            total += key[v];
        }
    }
    cout << "Total MST Cost = " << total << '\n';
}

int main() {
    int vertices, start;
    // Input: V, a symmetric V-by-V matrix, starting vertex.
    if (!(cin >> vertices) || vertices < 1 || vertices > MAX_VERTICES) {
        cerr << "Vertex count must be between 1 and 100.\n";
        return 1;
    }
    for (int u = 0; u < vertices; u++) {
        for (int v = 0; v < vertices; v++) {
            if (!read_weight(graph[u][v]) || (u == v && graph[u][v] != 0)) {
                cerr << "Invalid matrix: use bounded integers, INF, and zero diagonal.\n";
                return 1;
            }
        }
    }
    for (int u = 0; u < vertices; u++) {
        for (int v = 0; v < vertices; v++) {
            if (graph[u][v] != graph[v][u]) {
                cerr << "Prim requires a symmetric, undirected matrix.\n";
                return 1;
            }
        }
    }
    if (!(cin >> start) || start < 0 || start >= vertices) {
        cerr << "Invalid starting vertex.\n";
        return 1;
    }
    prim(vertices, start);
}
