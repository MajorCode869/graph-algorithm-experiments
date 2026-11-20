// Imagine buying cables from a price list, cheapest first. Buy a cable only
// when it joins two currently separate groups of connected houses.
// Kruskal stores selected graph edges and separately tracks connected groups.
// Worked example: docs/walkthroughs/10_kruskals.md
#include <algorithm>
#include <iostream>
using namespace std;

// const fixes these classroom capacities and supplies compile-time array sizes.
// Actual loops use the validated input counts, not these maximum capacities.
const int MAX_VERTICES = 100;
const int MAX_EDGES = 10000;

// A struct keeps one edge's endpoints and cost together during sorting.
struct Edge {
    // Endpoint IDs are small whole numbers, so int is appropriate.
    int source, destination;

    // long long is a signed integer type: zero/negative weights are allowed.
    // It provides ample range and matches the type used for the total cost.
    long long weight;
};

// An array of Edge records represents the input edge list. main() fills the
// first edge_count entries; later code never processes the unused entries.
Edge edges[MAX_EDGES];

// parent[v] is an int vertex ID leading toward v's SET REPRESENTATIVE (root).
// It is not necessarily an original graph edge, unlike Prim's parent array.
// parent[root] == root identifies a representative.
int parent[MAX_VERTICES];

// Rank is a nonnegative whole-number bound used to keep set trees shallow.
// It is NOT an edge cost or group size. After path compression it need not
// equal the actual height. Only ranks of current roots guide future unions.
int tree_rank[MAX_VERTICES];

// void means this helper updates the arrays instead of returning a value.
void make_set(int v) {
    // Before any edges are selected, each vertex forms a separate group.
    // It represents itself, so following parent pointers can stop immediately.
    parent[v] = v;

    // A single-vertex tree has no downward edges: its initial rank is 0.
    tree_rank[v] = 0;
}

// Return the int vertex ID of v's representative. Recursive calls follow
// parent pointers; unlike DFS, this searches a set tree, not the input graph.
int find(int v) {
    // If v is not its own parent, it is not the root: keep following parents.
    // When parent[v] == v, recursion stops and that root ID is returned.
    if (parent[v] != v) {
        // Path compression: find the root, then remember a direct shortcut.
        // Example: 3 -> 2 -> 0 becomes 3 -> 0 after find(3).
        // This changes the set representation, not the selected graph edges.
        parent[v] = find(parent[v]);
    }
    return parent[v];
}

void unite(int u, int v) {
    // Merge entire groups, so compare and attach their ROOTS, not arbitrary
    // interior vertices. find() can also compress the paths to these roots.
    int root_u = find(u);
    int root_v = find(v);

    // Same root means they are already in one group; nothing should change.
    if (root_u == root_v) return;

    // Attach the root of smaller rank below the one of larger rank.
    // This avoids making long parent chains, keeping future finds efficient.
    if (tree_rank[root_u] < tree_rank[root_v]) {
        parent[root_u] = root_v;
    } else if (tree_rank[root_u] > tree_rank[root_v]) {
        parent[root_v] = root_u;
    } else {
        // Equal ranks: either root can go on top. Our tie rule chooses root_u.
        // Joining two equally ranked trees raises the new root's rank by one.
        // Attaching a smaller-rank root in the earlier branches does not.
        parent[root_v] = root_u;
        tree_rank[root_u]++;
    }
}

// The sorting helper returns a bool: should a come before b?
// & passes each Edge by reference to avoid copying it for every comparison.
// const prevents this comparison from modifying either edge.
bool cheaper(const Edge &a, const Edge &b) {
    // Use strict <, not <=: equal weights must not each be "before" the other.
    return a.weight < b.weight;
}

void kruskal(int vertices, int edge_count) {
    // Sort only the filled range [edges, edges + edge_count).
    // The second endpoint is one PAST the last record, a standard C++ range.
    // stable_sort preserves input order for ties; tied choices may give
    // different valid MST edges, but the minimum total cost is unchanged.
    stable_sort(edges, edges + edge_count, cheaper);

    // Explicitly reset parents/ranks for each actual vertex. Zero-filled global
    // memory alone would be wrong: it would make every vertex point to root 0.
    for (int v = 0; v < vertices; v++) make_set(v);

    // A tree needs V-1 edges. MAX_VERTICES slots are enough for any valid V.
    // We need not initialize them: we print only the count entries we fill.
    Edge selected[MAX_VERTICES];

    // count is an int number of selected edges, initially none.
    // total is a long long sum, initially zero (no selected edge cost yet).
    int count = 0;
    long long total = 0;

    // i starts at 0, the cheapest sorted edge. BOTH conditions must be true:
    // i < edge_count: a real input edge remains, so edges[i] is valid.
    // count < vertices - 1: the spanning tree is not complete yet.
    // Each selected edge joins two groups, reducing the number of groups by 1.
    // Starting from V singleton groups, V-1 such joins leave one connected tree.
    for (int i = 0; i < edge_count && count < vertices - 1; i++) {
        // A small local copy gives this iteration a readable name for its edge.
        Edge edge = edges[i];

        // Different representatives mean no selected-edge path connects u and v.
        // Adding their edge joins groups without a cycle, so it is accepted.
        // Equal representatives mean a path already exists: adding this edge
        // would close a cycle. A self-loop is rejected for the same reason.
        if (find(edge.source) != find(edge.destination)) {
            // Post-increment: first write selected[count], then increase count.
            // Equivalent to: selected[count] = edge; count = count + 1;
            selected[count++] = edge;

            // += adds this accepted weight to the running cost, even if it is
            // zero or negative. Rejected edges never contribute to the sum.
            total += edge.weight;

            // Record the new connectivity so later edges see the merged group.
            unite(edge.source, edge.destination);
        }
        // Whether accepted or rejected, the for loop advances i to the next edge.
    }

    // If we exhausted the list without V-1 accepted edges, separate components
    // remain. Do not print a partial forest as a spanning tree of the whole graph.
    // For V=1, the required count is 0: the empty tree is valid and costs 0.
    if (count != vertices - 1) {
        cout << "Graph is disconnected; no spanning tree exists.\n";
        return;
    }
    cout << "MST Edges:\nEdge  Weight\n";
    // Print only initialized selected records, not the entire array capacity.
    for (int i = 0; i < count; i++) {
        cout << selected[i].source << " - " << selected[i].destination
             << "  " << selected[i].weight << '\n';
    }
    cout << "Total MST Cost = " << total << '\n';
}

int main() {
    // int holds whole-number counts. cin assigns these before use; the checks
    // below reject bad input or counts outside the fixed array capacities.
    int vertices, edge_count;
    // Input: V E, followed by E undirected edges: source destination weight.

    // ! detects a failed read. || rejects if ANY condition is invalid and
    // short-circuits left to right, protecting unread values after a failed read.
    if (!(cin >> vertices >> edge_count) || vertices < 1 || vertices > MAX_VERTICES ||
        edge_count < 0 || edge_count > MAX_EDGES) {
        cerr << "Invalid graph size. See README.\n";
        return 1;
    }
    for (int i = 0; i < edge_count; i++) {
        // This & creates an alias for edges[i], not a copy. Reading into edge
        // therefore fills the actual record that kruskal() will later sort.
        Edge &edge = edges[i];

        // Endpoints must lie in 0..vertices-1 before find() indexes its arrays.
        // Signed weights may be negative but must stay within the lab's bounds.
        // Parallel edges are allowed: the cycle check will choose as needed.
        if (!(cin >> edge.source >> edge.destination >> edge.weight) ||
            edge.source < 0 || edge.source >= vertices || edge.destination < 0 ||
            edge.destination >= vertices || edge.weight < -1000000 || edge.weight > 1000000) {
            cerr << "Invalid edge.\n";
            return 1;
        }
    }
    kruskal(vertices, edge_count);
}
