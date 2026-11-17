// Kruskal takes cheap edges only when they connect two separate groups.
#include <algorithm>
#include <iostream>
using namespace std;

const int MAX_VERTICES = 100;
const int MAX_EDGES = 10000;
struct Edge {
    int source, destination;
    long long weight;
};
Edge edges[MAX_EDGES];
int parent[MAX_VERTICES];
int tree_rank[MAX_VERTICES];

void make_set(int v) {
    parent[v] = v; // At first, each vertex is its own group.
    tree_rank[v] = 0;
}

int find(int v) {
    if (parent[v] != v) {
        parent[v] = find(parent[v]); // Remember a shortcut to the group leader.
    }
    return parent[v];
}

void unite(int u, int v) {
    int root_u = find(u);
    int root_v = find(v);
    if (root_u == root_v) return;
    // Put the shallower tree below the deeper one.
    if (tree_rank[root_u] < tree_rank[root_v]) {
        parent[root_u] = root_v;
    } else if (tree_rank[root_u] > tree_rank[root_v]) {
        parent[root_v] = root_u;
    } else {
        parent[root_v] = root_u;
        tree_rank[root_u]++; // Only equal ranks make the new rank grow.
    }
}

bool cheaper(const Edge &a, const Edge &b) {
    return a.weight < b.weight;
}

void kruskal(int vertices, int edge_count) {
    stable_sort(edges, edges + edge_count, cheaper);
    for (int v = 0; v < vertices; v++) make_set(v);
    Edge selected[MAX_VERTICES];
    int count = 0;
    long long total = 0;

    for (int i = 0; i < edge_count && count < vertices - 1; i++) {
        Edge edge = edges[i];
        if (find(edge.source) != find(edge.destination)) {
            // Different leaders mean there is no existing path between them.
            selected[count++] = edge;
            total += edge.weight;
            unite(edge.source, edge.destination);
        }
    }
    if (count != vertices - 1) {
        cout << "Graph is disconnected; no spanning tree exists.\n";
        return;
    }
    cout << "MST Edges:\nEdge  Weight\n";
    for (int i = 0; i < count; i++) {
        cout << selected[i].source << " - " << selected[i].destination
             << "  " << selected[i].weight << '\n';
    }
    cout << "Total MST Cost = " << total << '\n';
}

int main() {
    int vertices, edge_count;
    // Input: V E, followed by E undirected edges: source destination weight.
    if (!(cin >> vertices >> edge_count) || vertices < 1 || vertices > MAX_VERTICES ||
        edge_count < 0 || edge_count > MAX_EDGES) {
        cerr << "Invalid graph size. See README.\n";
        return 1;
    }
    for (int i = 0; i < edge_count; i++) {
        Edge &edge = edges[i];
        if (!(cin >> edge.source >> edge.destination >> edge.weight) ||
            edge.source < 0 || edge.source >= vertices || edge.destination < 0 ||
            edge.destination >= vertices || edge.weight < -1000000 || edge.weight > 1000000) {
            cerr << "Invalid edge.\n";
            return 1;
        }
    }
    kruskal(vertices, edge_count);
}
