// An Euler walk uses every edge once. Intermediate vertices need paired edges.
#include <iostream>
using namespace std;

const int MAX_VERTICES = 100;
int graph[MAX_VERTICES][MAX_VERTICES] = {};
int vertices;

void dfs(int u, bool visited[]) {
    visited[u] = true;
    for (int v = 0; v < vertices; v++) {
        if (graph[u][v] == 1 && !visited[v]) dfs(v, visited);
    }
}

bool connected(const int degree[]) {
    int start = -1;
    for (int v = 0; v < vertices; v++) {
        if (degree[v] > 0) {
            start = v;
            break;
        }
    }
    if (start == -1) return true; // No edges: the empty walk covers everything.
    bool visited[MAX_VERTICES] = {};
    dfs(start, visited);
    for (int v = 0; v < vertices; v++) {
        // Isolated vertices have no edges for our walk to cover.
        if (degree[v] > 0 && !visited[v]) return false;
    }
    return true;
}

void detect_euler() {
    int degree[MAX_VERTICES] = {};
    int odd_count = 0;
    cout << "Vertex  Degree\n";
    for (int u = 0; u < vertices; u++) {
        for (int v = 0; v < vertices; v++) degree[u] += graph[u][v];
        if (degree[u] % 2 == 1) odd_count++;
        cout << u << "  " << degree[u] << '\n';
    }
    if (!connected(degree)) {
        cout << "Neither Euler path nor Euler circuit exists\n";
    } else if (odd_count == 0) {
        cout << "Euler circuit exists\nEuler path exists\n";
    } else if (odd_count == 2) {
        cout << "Euler path exists, but Euler circuit does not\n";
    } else {
        cout << "Neither Euler path nor Euler circuit exists\n";
    }
}

int main() {
    int edges;
    // Input: V E, followed by E simple undirected edges.
    if (!(cin >> vertices >> edges) || vertices < 1 || vertices > MAX_VERTICES ||
        edges < 0 || edges > vertices * (vertices - 1) / 2) {
        cerr << "Invalid size for a simple graph.\n";
        return 1;
    }
    for (int i = 0; i < edges; i++) {
        int u, v;
        if (!(cin >> u >> v) || u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cerr << "Invalid edge.\n";
            return 1;
        }
        if (u == v || graph[u][v] == 1) {
            cerr << "Self-loops and repeated edges are not allowed in this experiment.\n";
            return 1;
        }
        graph[u][v] = graph[v][u] = 1;
    }
    detect_euler();
}
