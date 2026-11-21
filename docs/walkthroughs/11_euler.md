# Experiment 11: Euler detection, built from the basics

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_11_euler.cpp) · [Flowchart to draw](../flowcharts/README.md#euler-detection) · [MCQs](../mcq/questions.md) · [Explained answers](../mcq/answers.md)

## First, understand what we are trying to do

> “Imagine walking along every street exactly once, without jumping between streets. You may revisit a junction. We check whether such a walk exists, and whether it can finish where it started.”

A **vertex** is a junction; an **edge** is a street connecting two junctions. Edges here are **undirected**: you may use a street in either direction, but using it in one direction already counts as using that edge.

- **Euler path:** a continuous walk using every edge exactly once. Also called an Euler trail; vertices may repeat.
- **Euler circuit:** such a walk that returns to its starting vertex.

This experiment counts a circuit as an Euler path too. **The program detects existence; it does not construct or print the walk.** Our example walks explain its answers.

## Concepts before code

### 1. What is degree?

A vertex's **degree** is the number of edges touching it. Count the lines at that vertex:

```text
(0) ─── (1) ─── (2)
         │
        (3)
```

| Vertex | Edges touching it | Degree |
| --- | --- | ---: |
| 0 | 0–1 | 1 |
| 1 | 0–1, 1–2, 1–3 | 3 |
| 2 | 1–2 | 1 |
| 3 | 1–3 | 1 |

The numbers inside circles are **vertex IDs**, not degrees or costs. A degree of 0 means an **isolated vertex**: no edge touches it.

**Even** degrees are divisible by 2: 0, 2, 4, … . **Odd** degrees leave a remainder of 1: 1, 3, 5, … . In C++, `%` gives the remainder:

```text
2 % 2 = 0 → even degree
3 % 2 = 1 → odd degree
```

We test the **degree**, not the vertex ID. Vertex 3 could have degree 2 and therefore be even-degree.

### 2. Why should odd or even matter to a walk?

At an ordinary stop along the walk, you **arrive along one edge and leave along another**:

```text
arrive → (vertex) → leave
          2 edges used
```

Each visit uses a pair of edges. You cannot leave along the arrival edge because that would reuse it.

| Degree | How its edges can be used |
| ---: | --- |
| 2 | One arrival/departure pair |
| 4 | Two pairs: visit that vertex twice |
| 1 | One unpaired edge: start here or finish here |
| 3 | One pair plus one unpaired edge: again, it must be an endpoint |

**An odd-degree vertex needs to be an endpoint.** At the start you can leave without first arriving; at the finish you can arrive without leaving again. A single open walk has exactly two endpoints, so it needs **exactly two odd-degree vertices**.

For a circuit, the first departure pairs with the final arrival at the starting vertex too. Every edge at every vertex is paired, so **all degrees must be even**.

This is about using **every edge**, not visiting every vertex once. For example, `0 → 1 → 2 → 0 → 3 → 4 → 0` covers two triangles sharing vertex 0. Vertex 0 has degree 4 and is revisited; none of the six edges repeats.

### 3. Why aren't degrees enough?

Two separate triangles each have degree 2 at every vertex. But you cannot walk from one triangle to the other: there is no connecting edge.

We therefore need **connectivity**: starting at a vertex with an edge, can we reach every other vertex that has an edge? Ignore isolated vertices; they add no streets to cover.

| All vertices with edges connected? | Number of odd-degree vertices | Answer |
| --- | ---: | --- |
| No | Any | Neither |
| Yes | 0 | Circuit and path |
| Yes | 2 | Open path only; start at one odd vertex and finish at the other |
| Yes | 4 or more | Neither: too many required endpoints |

Why can’t the final odd count be 1 or 3? Every undirected edge contributes 1 to each endpoint, so **sum of degrees = 2 × number of edges**. That sum is even; an odd number of odd-degree vertices would make it odd.

These conditions are sufficient too: in a connected all-even graph, follow unused edges to form a closed walk. If edges remain, start another closed walk at a shared vertex and insert it into the first. Repeat until all edges are covered. With two odd vertices, imagine adding a temporary edge between them to make all degrees even; removing that edge from the resulting circuit opens it into a path. This is reasoning about existence, not an extra step in our program.

## Data structures: what we store

| Data | Type and initial value | Meaning and reason |
| --- | --- | --- |
| `vertices` | `int`, read from input | Number of vertices; valid IDs are 0 through `vertices - 1`. |
| `edges` | `int`, read from input | Number of edge records to read; one record describes one undirected edge. |
| `graph[u][v]` | `int` matrix, initially all 0 | 1 means edge u–v exists; 0 means absent. Row sums count edges touching u. |
| `degree[u]` | `int` array, initially all 0 | Number of edges touching u. Start at 0 because we will add each row entry. |
| `odd_count` | `int`, initially 0 | Number of **vertices** with odd degree, not the sum of their degrees. |
| `visited[v]` | `bool` array, initially all `false` | Whether connectivity DFS has reached v. It does not record used edges. |
| `start` | `int`, initially −1 | First vertex with an edge. −1 means “none found”; it is not a valid vertex ID. |

`{}` zero-initializes the arrays: integer entries become 0 and boolean entries become `false`. `int` suits whole-number counts and IDs; `bool` suits yes/no answers. `MAX_VERTICES = 100` sets capacity; loops use the actual input size.

### How the matrix represents one undirected edge

For edge 0–1, the program sets both `graph[0][1] = 1` and `graph[1][0] = 1`. These represent **one street usable from either end**, not two streets. It contributes 1 to degree 0 and 1 to degree 1.

This program accepts a **simple graph**: no edge from a vertex to itself and no repeated edge. Its 0/1 matrix cannot count multiple edges between the same pair. A self-loop would contribute 2 to degree, which a single diagonal 1 would not represent correctly.

## Functions: understand each helper before the walkthrough

### `dfs(u, visited)`: mark everything reachable from u

`u` is an `int` vertex ID. `visited` is the shared boolean array, so recursive calls update the same entries. `void` means this helper updates that array without returning a value.

```cpp
void dfs(int u, bool visited[]) {
    visited[u] = true;
    for (int v = 0; v < vertices; v++) {
        if (graph[u][v] == 1 && !visited[v]) dfs(v, visited);
    }
}
```

| Code | Read it aloud | Why it is needed |
| --- | --- | --- |
| `visited[u] = true` | “Mark this vertex before exploring.” | Prevents repeated exploration, such as 0 → 1 → 0 → 1 forever. |
| `v = 0; v < vertices; v++` | “Check every possible neighbor ID.” | Matrix rows contain one cell per vertex. `<` avoids the invalid index `vertices`. |
| `graph[u][v] == 1` | “Is there an edge from u to v?” | We cannot jump to an unrelated vertex. |
| `!visited[v]` | “Has v not been reached yet?” | `!` means NOT. Skip vertices already explored or being explored. |
| `&&` | “Both must be true.” | Follow only an existing edge to an unvisited vertex. |
| `dfs(v, visited)` | “Explore v, then resume this row.” | Recursion pauses the current call; it resumes after the deeper call finishes. |

When a call finishes its row, it returns. If every neighbor is absent or already visited, it makes no further recursive calls.

**This DFS checks reachability, not an Euler route.** Revisiting vertices is allowed in an Euler walk, but unnecessary for finding which vertices are connected.

### `connected(degree)`: can one walk reach all the edges?

It returns a `bool`. The `const int degree[]` parameter lets it read the degree array without changing its entries.

```cpp
int start = -1;
for (int v = 0; v < vertices; v++) {
    if (degree[v] > 0) {
        start = v;
        break;
    }
}
if (start == -1) return true;
```

Find the first vertex with an edge; `break` stops the search once found. We cannot always start at 0: it might be isolated while vertices 1, 2, and 3 form a triangle. Here `start` is only a **connectivity-test starting point**, not a chosen Euler-path endpoint.

If `start` remains −1, there are no edges. This implementation accepts an empty walk, so it reports connectivity sufficient for Euler detection without calling DFS on −1.

Otherwise create a fresh all-false `visited` array, call `dfs(start, visited)`, then check:

```cpp
if (degree[v] > 0 && !visited[v]) return false;
```

Both parts matter: **v has an edge AND DFS could not reach it**. That means some edges are unreachable. An unvisited degree-zero vertex is harmless. If no such failure exists, return `true`.

### `detect_euler()`: count, check connectivity, decide

For each vertex u:

```cpp
for (int v = 0; v < vertices; v++) degree[u] += graph[u][v];
if (degree[u] % 2 == 1) odd_count++;
```

`+=` adds each 0 or 1 to the row's degree. Test parity **after finishing the row**, then `++` adds one odd vertex to `odd_count`. Print that vertex's degree.

The final conditions run in this order:

| Condition | Why this branch exists |
| --- | --- |
| `!connected(degree)` | Unreachable edges make a single walk impossible, even with all-even degrees. |
| `odd_count == 0` | Every vertex can pair arrivals and departures: print circuit and path. |
| `odd_count == 2` | Two unpaired endpoints: print path only. |
| `else` | More than two odd vertices: print neither. |

An `else if` is considered only when earlier conditions failed. Thus the degree-based success branches are reached only after connectivity passes.

### `main()`: read the graph and start detection

The input begins with `V E`, followed by E endpoint pairs. `main()` validates them, fills both matrix entries per edge, and calls `detect_euler()`.

- Input uses `i < edges` because it reads **edge records**. DFS and degree scans use `v < vertices` because they inspect **vertex IDs**.
- `u == v` rejects self-loops; `graph[u][v] == 1` rejects duplicate edges, including a reversed duplicate.
- `V(V−1)/2` is the maximum simple undirected edge count: each vertex has V−1 possible partners, and division by 2 avoids counting each pair twice.

Execution order: **`main()` → `detect_euler()` → `connected()` → `dfs()`**. DFS returns to `connected()`, which returns a boolean to `detect_euler()` for the final decision.

## Main worked example: a square

### 1. Read the input and draw it

[Runnable input](../../examples/experiment_11.in):

```text
4 4
0 1
1 2
2 3
3 0
```

```text
(0) ─── (1)
 │       │
(3) ─── (2)
```

There are four vertices and four edges. Vertex labels name the junctions; there are no weights in this experiment.

### 2. Build the matrix and count degrees

```text
            Column v
            0 1 2 3
Row u = 0   0 1 0 1
Row u = 1   1 0 1 0
Row u = 2   0 1 0 1
Row u = 3   1 0 1 0
```

Start with `degree = [0,0,0,0]` and `odd_count = 0`. For row 0, the additions are `0 → 0 → 1 → 1 → 2`. Its final degree is 2, so `2 % 2 == 1` is false: no increment.

| Row finished | Calculation | `degree` so far | `odd_count` |
| ---: | --- | --- | ---: |
| 0 | 0+1+0+1 = 2 | `[2,0,0,0]` | 0 |
| 1 | 1+0+1+0 = 2 | `[2,2,0,0]` | 0 |
| 2 | 0+1+0+1 = 2 | `[2,2,2,0]` | 0 |
| 3 | 1+0+1+0 = 2 | `[2,2,2,2]` | 0 |

Check: degree sum is 8 = 2 × 4 edges. The circuit decision still waits for connectivity.

### 3. Trace connectivity, including the visited array

`start` changes from −1 to 0 because `degree[0] > 0`. Stop searching. Initialize `visited = [false,false,false,false]`.

| Action | Reason | `visited` afterward, ordered 0–3 |
| --- | --- | --- |
| Enter `dfs(0)` | Mark the starting vertex. | `[true,false,false,false]` |
| From 0, call `dfs(1)` | Edge 0–1 exists; 1 is unvisited. | `[true,true,false,false]` |
| At 1, skip 0; call `dfs(2)` | 0 is visited; 2 is an unvisited neighbor. | `[true,true,true,false]` |
| At 2, skip 1; call `dfs(3)` | 1 is visited; 3 is an unvisited neighbor. | `[true,true,true,true]` |
| At 3, skip neighbors 0 and 2; return | Both were already visited. | `[true,true,true,true]` |
| Finish calls for 2, then 1, then 0 | No unvisited neighbors remain. | `[true,true,true,true]` |

Specifically, when `dfs(0)` resumes its paused row, it checks v=2 (no edge), then v=3 (edge exists, but already visited). At v=4, `4 < 4` is false, ending the scan.

For every vertex, `degree[v] > 0` is true but `!visited[v]` is false. Therefore the failure condition is never true: `connected()` returns `true`.

### 4. Choose the answer and verify a walk

`!connected(degree)` is false, so skip the failure branch. `odd_count == 0` is true, so print:

```text
Vertex  Degree
0  2
1  2
2  2
3  2
Euler circuit exists
Euler path exists
```

One valid circuit is **0 → 1 → 2 → 3 → 0**. It uses edges 0–1, 1–2, 2–3, 3–0 once each and returns to 0. The DFS discovery order was 0,1,2,3; it checked connectivity, not construction of this circuit.

## Change the graph: see why each condition matters

### A. Remove the closing edge: exactly two odd vertices

```text
4 3
0 1
1 2
2 3
```

```text
(0) ─── (1) ─── (2) ─── (3)
```

| Vertex | Degree | Odd? | `odd_count` after this vertex |
| ---: | ---: | --- | ---: |
| 0 | 1 | Yes | 1 |
| 1 | 2 | No | 1 |
| 2 | 2 | No | 1 |
| 3 | 1 | Yes | 2 |

The temporary `odd_count = 1` is fine: we have not counted every vertex yet. Connectivity DFS reaches all four vertices. The final odd count is 2, so the output is:

```text
Vertex  Degree
0  1
1  2
2  2
3  1
Euler path exists, but Euler circuit does not
```

Walk **0 → 1 → 2 → 3**: leave 0, arrive/leave at 1 and 2, finish at 3. Returning to 0 would require reusing an edge. The endpoints must be the odd vertices; starting at an even vertex cannot cover all edges in one walk.

### B. Four odd vertices: connectivity alone cannot help

```text
4 3
0 1
0 2
0 3
```

```text
        (1)
         │
(2) ─── (0) ─── (3)
```

Degrees are `[3,1,1,1]`; `odd_count` goes 1,2,3,4. DFS reaches all vertices, so connectivity passes, but neither success count matches:

```text
Vertex  Degree
0  3
1  1
2  1
3  1
Neither Euler path nor Euler circuit exists
```

Try **1 → 0 → 2**. You are stuck at 2: its only edge was just used, while edge 0–3 remains unused. Each of the three leaves would need to be an endpoint, but one walk has only two. The center is also odd, giving four odd vertices in total.

### C. Zero odd vertices, but unreachable edges

```text
6 6
0 1
1 2
2 0
3 4
4 5
5 3
```

```text
  (0)         (3)
  / \         / \
(1)─(2)     (4)─(5)
```

Degrees are `[2,2,2,2,2,2]`, so `odd_count = 0`. DFS from 0 leaves `visited = [true,true,true,false,false,false]`.

At vertex 3, `degree[3] > 0 && !visited[3]` becomes **true AND true**. `connected()` returns false, so the program never reaches the `odd_count == 0` success branch:

```text
Vertex  Degree
0  2
1  2
2  2
3  2
4  2
5  2
Neither Euler path nor Euler circuit exists
```

Each triangle has its own circuit, but there is no single continuous walk covering both.

### D. Isolated vertices and an empty graph

| Input | Degree and connectivity state | Decision |
| --- | --- | --- |
| `4 3`, edges 1–2, 2–3, 3–1 | Degrees `[0,2,2,2]`; start=1; visited `[false,true,true,true]`. Vertex 0 is unvisited but its degree is 0. | Circuit and path exist: 1 → 2 → 3 → 1. |
| `3 0`, no edges | Degrees `[0,0,0]`; start stays −1; DFS is skipped; odd count is 0. | Circuit and path exist under this program's empty-walk convention. |

This explains both `degree[v] > 0` checks: choose a useful starting vertex, then demand reachability only for vertices with edges.

## Run and explain it yourself

From the repository root:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_11_euler.cpp -o build/experiment_11_euler
./build/experiment_11_euler < examples/experiment_11.in
```

The matrix-based algorithm takes O(V²) time: row summing and DFS row scans inspect at most V² entries each. It uses a fixed 100×100 matrix; the active V×V portion is O(V²), with O(V) active degree, visited, and recursive-call storage.

**Teach it back:**

1. Why does degree 3 require an endpoint? One arrival/departure pair leaves one edge unpaired.
2. Why can an even-degree graph still fail? Some edges might be in disconnected groups.
3. Does `visited` mean “this edge has been used”? No; it marks vertices reached by the connectivity check.
4. Why doesn't DFS revisit vertices even though an Euler walk may? Reachability needs each vertex explored once; constructing an edge-covering walk is a different task.
