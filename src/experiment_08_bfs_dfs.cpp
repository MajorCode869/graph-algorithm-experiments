// BFS explores nearby vertices first. DFS follows one branch before coming back.
#include <iostream>
using namespace std;

const int MAX_VERTICES = 100;
int graph[MAX_VERTICES][MAX_VERTICES] = {};
int vertices;

void bfs(int start) {
    bool visited[MAX_VERTICES] = {};
    int waiting[MAX_VERTICES];
    int front = 0, rear = 0;

    // Mark on entry to the queue so each vertex joins the waiting line once.
    visited[start] = true;
    waiting[rear++] = start;
    while (front < rear) {
        int u = waiting[front++];
        cout << u << ' ';
        for (int v = 0; v < vertices; v++) {
            if (graph[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                waiting[rear++] = v;
            }
        }
    }
}

void dfs(int u, bool visited[]) {
    visited[u] = true;
    cout << u << ' ';
    for (int v = 0; v < vertices; v++) {
        if (graph[u][v] == 1 && !visited[v]) {
            dfs(v, visited); // Finish this branch, then return to try the next.
        }
    }
}

int main() {
    int edges, directed;
    // Input: V E, graph type (0 = undirected, 1 = directed), edges, start.
    if (!(cin >> vertices >> edges >> directed) || vertices < 1 ||
        vertices > MAX_VERTICES || edges < 0 || edges > 10000 ||
        (directed != 0 && directed != 1)) {
        cerr << "Invalid graph size or type. See README.\n";
        return 1;
    }
    for (int i = 0; i < edges; i++) {
        int u, v;
        if (!(cin >> u >> v) || u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cerr << "Invalid edge.\n";
            return 1;
        }
        graph[u][v] = 1;
        if (!directed) graph[v][u] = 1;
    }
    int start;
    if (!(cin >> start) || start < 0 || start >= vertices) {
        cerr << "Invalid starting vertex.\n";
        return 1;
    }

    cout << "Adjacency Matrix:\n";
    for (int u = 0; u < vertices; u++) {
        for (int v = 0; v < vertices; v++) cout << graph[u][v] << ' ';
        cout << '\n';
    }
    cout << "Starting Vertex: " << start << "\nBFS Traversal:\n";
    bfs(start);
    cout << "\nDFS Traversal:\n";
    bool visited[MAX_VERTICES] = {}; // DFS needs a fresh record of visits.
    dfs(start, visited);
    cout << '\n';
}
