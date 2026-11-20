// Imagine connecting houses with cables at the smallest total cost.
// Prim grows ONE connected tree by repeatedly adding its cheapest outgoing edge.
// A minimum spanning tree (MST) connects every vertex without a cycle.
// Worked example: docs/walkthroughs/09_prims.md
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// Vertex IDs/counts fit in int. const fixes the capacity used by our arrays;
// the input vertices value may be smaller, so loops use that actual count.
const int MAX_VERTICES = 100;

// long long holds large signed integers: it can represent negative costs AND
// our large sentinel. 1LL is a long long literal; shifting it left 60 places
// gives 2^60. This avoids trying to do that shift in a smaller int type.
// INF is a finite marker meaning "no connection known", not a real price.
// Input weights are limited to +/-1,000,000, safely below this marker.
const long long INF = 1LL << 60;

// graph[u][v] is a cable's cost, or INF if no cable exists.
// long long matches the key and INF types. Unlike the BFS 0/1 matrix,
// zero here is a valid edge cost, so zero must NOT mean "no edge".
// main() explicitly reads all cells in the active vertices-by-vertices area.
long long graph[MAX_VERTICES][MAX_VERTICES];

// bool reports whether parsing succeeded. The & makes weight a reference:
// assigning to it fills the caller's matrix cell, rather than a local copy.
bool read_weight(long long &weight) {
    // string can hold either the word INF or numeric text such as -4 or 0.
    string token;
    // ! means NOT: stop if no input token could be read.
    if (!(cin >> token)) return false;
    if (token == "INF") {
        weight = INF;
        return true;
    }

    // Parse just this token as an integer. A char can hold one extra character:
    // it lets us reject a token such as "12abc" instead of silently accepting 12.
    istringstream number(token);
    char extra;

    // All three checks must succeed: integer read, no leftover character,
    // and value within the lab's allowed range. && short-circuits left to
    // right, so later checks run only after successful numeric parsing.
    return (number >> weight) && !(number >> extra) &&
           weight >= -1000000 && weight <= 1000000;
}

// const arrays may be inspected here but not modified through these parameters.
// Return an int vertex ID, or -1 when no eligible finite key exists.
int find_min_key(const long long key[], const bool in_mst[], int vertices) {
    // -1 is outside the valid ID range 0..vertices-1, so it means "none found".
    int best = -1;

    // Any valid connection cost is smaller than INF. Starting smallest at 0
    // would incorrectly reject positive-cost edges as candidates.
    long long smallest = INF;
    for (int v = 0; v < vertices; v++) {
        // !in_mst[v]: consider only vertices outside the current tree.
        // key[v] < smallest: keep the cheapest finite connection seen so far.
        // Strict < ignores INF keys and keeps the first (lowest ID) on a tie.
        if (!in_mst[v] && key[v] < smallest) {
            smallest = key[v];
            best = v;
        }
    }
    return best; // -1 means no remaining vertex can be reached.
}

void prim(int vertices, int start) {
    // key[v] stores the cheapest SINGLE edge connecting outside vertex v to
    // the current tree. This is not a shortest-path distance from start.
    // long long matches graph weights, including the large INF marker.
    long long key[MAX_VERTICES];

    // parent[v] is the int ID of the tree vertex providing that cheapest edge.
    // For example, parent[2] = 1 and key[2] = 3 mean "connect 2 via edge 1-2
    // of cost 3". These parent entries will describe the actual MST edges.
    int parent[MAX_VERTICES];

    // Membership is a yes/no question, so bool is sufficient.
    // {} sets every entry to false: no vertex has joined the tree yet.
    bool in_mst[MAX_VERTICES] = {};
    for (int v = 0; v < vertices; v++) {
        // Initially no connecting offer is known for any vertex.
        key[v] = INF;
        // -1 means "no parent edge recorded"; 0 would be a real vertex ID.
        parent[v] = -1;
    }

    // Make the chosen start the only finite candidate, so it is selected first.
    // Zero is the cost of starting the tree, not the weight of a selected edge.
    key[start] = 0;

    // Each successful iteration adds one vertex. We need V iterations for V
    // vertices, although only V-1 edges are selected: the start needs no edge.
    for (int step = 0; step < vertices; step++) {
        int u = find_min_key(key, in_mst, vertices);

        // All remaining keys are INF if the start's component is exhausted.
        // No spanning tree can connect a disconnected graph. Return BEFORE
        // indexing in_mst[u], because -1 is not a valid array position.
        if (u == -1) {
            cout << "Graph is disconnected; no spanning tree exists.\n";
            return;
        }
        in_mst[u] = true; // Finalize u's membership; it cannot be selected again.

        // u is fixed while v checks every possible neighbor (0..vertices-1).
        for (int v = 0; v < vertices; v++) {
            // Both conditions must hold:
            // 1. v is outside the tree; we do not change completed connections.
            // 2. u offers a cheaper connecting edge than v's current offer.
            // A missing edge has cost INF, so it cannot be < key[v]; this also
            // checks edge existence without incorrectly rejecting zero weights.
            if (!in_mst[v] && graph[u][v] < key[v]) {
                // Example: an offer of 3 replaces INF or 5, but not 2.
                // Replace BOTH price and provider so they keep describing
                // the same edge. Equal prices keep the earlier parent.
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Start the sum at 0, the identity for addition. long long matches the
    // edge-cost type and provides ample range for the validated sum.
    long long total = 0;
    cout << "MST Edges:\nEdge  Weight\n";
    for (int v = 0; v < vertices; v++) {
        if (v != start) {
            // Every vertex except start contributes exactly one parent edge.
            // The start has parent -1 and must not be printed as an edge.
            // This loop prints in vertex order, not necessarily selection order.
            cout << parent[v] << " - " << v << "  " << key[v] << '\n';
            total += key[v];
        }
    }
    cout << "Total MST Cost = " << total << '\n';
}

int main() {
    // Counts and vertex IDs are whole numbers, so use int. cin assigns them
    // before they are used; a failed read exits instead of continuing.
    int vertices, start;
    // Input: V, a symmetric V-by-V matrix, starting vertex.

    // Reject failed input, an empty vertex set, or more vertices than capacity.
    // || means any one of these invalid conditions is enough to stop.
    if (!(cin >> vertices) || vertices < 1 || vertices > MAX_VERTICES) {
        cerr << "Vertex count must be between 1 and 100.\n";
        return 1;
    }
    for (int u = 0; u < vertices; u++) {
        for (int v = 0; v < vertices; v++) {
            // Read every active matrix cell. On the diagonal (u == v), require
            // the handout's zero convention. Elsewhere, 0 and negative weights
            // are valid; a missing edge must be entered as INF.
            if (!read_weight(graph[u][v]) || (u == v && graph[u][v] != 0)) {
                cerr << "Invalid matrix: use bounded integers, INF, and zero diagonal.\n";
                return 1;
            }
        }
    }
    for (int u = 0; u < vertices; u++) {
        for (int v = 0; v < vertices; v++) {
            // An undirected cable has the same price from either endpoint.
            // Symmetry also requires INF in both directions for missing edges.
            if (graph[u][v] != graph[v][u]) {
                cerr << "Prim requires a symmetric, undirected matrix.\n";
                return 1;
            }
        }
    }
    // Check the start before prim() uses it as an index into key[].
    if (!(cin >> start) || start < 0 || start >= vertices) {
        cerr << "Invalid starting vertex.\n";
        return 1;
    }
    prim(vertices, start);
}
