// Think of vertices as rooms and edges as doors between them.
// BFS uses a waiting line: first discovered, first processed.
// DFS follows one branch as far as possible, then returns to try another.
// Worked example: docs/walkthroughs/08_bfs_dfs.md
// Read main() for input/output, then bfs() or dfs() for the actual algorithm.
#include <iostream>
using namespace std;

// const means this capacity cannot be reassigned. It also gives our arrays
// a compile-time size. Capacity 100 is different from the input vertex count.
const int MAX_VERTICES = 100;

// A 2D int array is a table: graph[u][v] is 1 for an edge and 0 for no edge.
// int keeps the 0/1 matrix easy to enter and display in this experiment.
// {} initializes every cell to 0: initially we have not added any edges.
// A global matrix lets main(), bfs(), and dfs() use the same graph.
int graph[MAX_VERTICES][MAX_VERTICES] = {};

// A count is a whole number, so int is appropriate. main() reads and checks
// it before any traversal. Valid vertex IDs are 0 through vertices - 1.
int vertices;

// void: this function prints a traversal rather than returning a result.
// start is an int vertex ID, not a queue position; main() validates it first.
void bfs(int start) {
    // bool stores true/false. Here true means "already discovered", including
    // a vertex that is still waiting to be processed. It does not mean finished.
    // {} sets all entries to false. A fresh local array starts each BFS afresh.
    bool visited[MAX_VERTICES] = {};

    // This int array stores vertex IDs. We need at most one entry per vertex
    // because we mark on enqueue and never enqueue a marked vertex again.
    // It need not start at zero: we only read slots that have been written.
    int waiting[MAX_VERTICES];

    // These ints are ARRAY POSITIONS, not vertex IDs or memory pointers.
    // front = position to remove next; rear = position to insert next.
    // Both start at 0 because the queue has no items and insertion starts at 0.
    // rear points ONE PAST the last queued item, not at that item.
    int front = 0, rear = 0;

    // The starting vertex is discovered immediately. Mark it before queuing
    // so an edge back to it will not add it again later.
    visited[start] = true;

    // Post-increment uses the old rear first, then increases it by 1.
    // Equivalent to: waiting[rear] = start; rear = rear + 1;
    waiting[rear++] = start;

    // Pending items occupy positions front through rear - 1.
    // Therefore rear - front is their count, and front < rear means nonempty.
    // With front == rear, there is no queued item to read. Using <= would
    // incorrectly read the next unused slot. Neither index decreases here.
    while (front < rear) {
        // Dequeue: read the oldest waiting vertex, then advance front.
        // Equivalent to: int u = waiting[front]; front = front + 1;
        // The old array value is not erased, but it is outside the active queue.
        // u is the vertex whose neighbors we will inspect in this iteration.
        int u = waiting[front++];
        cout << u << ' ';

        // v is a candidate neighbor ID, starting at the first possible ID, 0.
        // v < vertices scans exactly 0,...,vertices-1, not the unused capacity.
        // For vertices = 6, v takes 0..5. When v becomes 6, the test is false.
        // u stays fixed while v scans this matrix row; v restarts at 0 for
        // each newly dequeued u. This is NOT a comparison of V with itself.
        for (int v = 0; v < vertices; v++) {
            // && means BOTH conditions must hold:
            // 1. graph[u][v] == 1: a direct edge from u to v actually exists.
            //    Without this check, we would enqueue unrelated vertices.
            // 2. !visited[v]: v has not already been discovered (! means NOT).
            //    Without this check, cycles/shared neighbors cause duplicates.
            if (graph[u][v] == 1 && !visited[v]) {
                // Mark NOW, not when v is later removed. If two vertices both
                // lead to v, the second must see that v is already waiting.
                visited[v] = true;

                // Add the newly discovered vertex at the back of the line.
                // Earlier discoveries keep their earlier turn: this is FIFO
                // (first in, first out), which produces breadth-first layers.
                waiting[rear++] = v;
            }
        }
        // The queue may have become temporarily empty just after dequeue.
        // That does not interrupt this body: the neighbor scan can refill it.
        // Only now does control return to the while condition.
    }
    // A disconnected/unreachable vertex is never enqueued from this start.
}

// visited[] gives access to the caller's bool array; it is not a fresh copy.
// Recursive calls share those flags, but each call has its own u and loop v.
void dfs(int u, bool visited[]) {
    // Mark before following edges, so an edge back to u cannot recurse forever.
    visited[u] = true;
    cout << u << ' ';

    // As in BFS, check each possible neighbor ID, not just the next integer ID.
    for (int v = 0; v < vertices; v++) {
        // Follow only real edges to vertices not already discovered.
        if (graph[u][v] == 1 && !visited[v]) {
            dfs(v, visited); // Finish this branch, then return to try the next.
        }
    }
    // When no unvisited neighbors remain, this call returns to its caller.
    // We do not clear visited[u] on return: u must stay marked for the traversal.
}

int main() {
    // edges counts input records. directed is read as an int so we can reject
    // values other than exactly 0 or 1, instead of treating any nonzero as true.
    // These locals get their values from cin before they are used.
    int edges, directed;
    // Input: V E, graph type (0 = undirected, 1 = directed), edges, start.

    // !(cin >> ...) detects missing/non-integer input or an out-of-range int.
    // || means any invalid condition is enough to reject the input. It checks
    // left to right and stops at the first true condition, so a failed read
    // prevents later conditions from inspecting unread local variables.
    // 1..100 keeps vertex access within capacity. The edge-record limit is a
    // classroom input bound; duplicate records just set the same matrix cell.
    // For directed, BOTH "not 0" and "not 1" must hold to reject the value.
    if (!(cin >> vertices >> edges >> directed) || vertices < 1 ||
        vertices > MAX_VERTICES || edges < 0 || edges > 10000 ||
        (directed != 0 && directed != 1)) {
        cerr << "Invalid graph size or type. See README.\n";
        return 1; // Exit with an error status; do not run on invalid input.
    }

    // Start i at 0 and stop before edges: read exactly the requested records.
    for (int i = 0; i < edges; i++) {
        // Each endpoint is a whole-number vertex ID; input assigns both ints.
        int u, v;

        // Check both IDs BEFORE indexing graph. Negative IDs and IDs equal to
        // or above vertices are invalid, even if an array has spare capacity.
        if (!(cin >> u >> v) || u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cerr << "Invalid edge.\n";
            return 1;
        }
        graph[u][v] = 1;

        // !directed is true for 0. An undirected door works both ways, so store
        // the reverse edge too. For directed = 1, only the entered edge exists.
        if (!directed) graph[v][u] = 1;
    }
    int start;

    // Ensure visited[start] and the starting matrix row will be valid accesses.
    if (!(cin >> start) || start < 0 || start >= vertices) {
        cerr << "Invalid starting vertex.\n";
        return 1;
    }

    cout << "Adjacency Matrix:\n";
    // The outer loop chooses a row; the inner loop prints every column in it.
    for (int u = 0; u < vertices; u++) {
        for (int v = 0; v < vertices; v++) cout << graph[u][v] << ' ';
        cout << '\n';
    }
    cout << "Starting Vertex: " << start << "\nBFS Traversal:\n";
    bfs(start);
    cout << "\nDFS Traversal:\n";

    // DFS needs all flags false at its start. BFS's visited array was local to
    // bfs(); this is a separate array, shared only by the recursive DFS calls.
    // Reusing already-true flags would wrongly skip vertices in the new search.
    bool visited[MAX_VERTICES] = {};
    dfs(start, visited);
    cout << '\n';
    // Reaching the end of main() implicitly returns 0 (successful completion).
}
