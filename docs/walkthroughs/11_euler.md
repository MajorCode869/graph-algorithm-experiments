# Experiment 11: Euler path and circuit

[C++ program](../../src/experiment_11_euler.cpp) · [All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [Flowchart](../flowcharts/README.md#euler-detection) · [MCQs](../mcq/questions.md)

## 1. What are we checking?

Imagine drawing a graph without lifting your pen or drawing over an edge twice.

- A **walk** follows existing edges from vertex to vertex. In an ordinary walk, repetitions are allowed.
- A **circuit** returns to its starting vertex without repeating an edge.
- An **Euler path** uses **every edge exactly once**. Vertices may repeat.
- An **Euler circuit** is an Euler path that **starts and ends at the same vertex**.

An Euler circuit also counts as an Euler path in this experiment. The C++ program tells us whether these exist; it does not print the actual route. The graph is undirected, so using 0–1 and then 1–0 would repeat the same edge.

## 2. Degree gives us the rule

**Degree = number of edges touching a vertex.** In `0–1–2`, the degrees are `[1,2,1]`: one edge touches 0, two touch 1, and one touches 2.

An **odd degree** is 1, 3, 5, …; an **even degree** is 0, 2, 4, … . Count how many vertices have odd degree, not how many have odd-numbered IDs.

**First, all vertices that have edges must be connected.** Otherwise you would have to lift your pen to reach another part. Ignore isolated vertices: they have no edges to draw.

Once that connectivity check passes:

| Odd-degree vertices | Result |
| ---: | --- |
| **0** | Euler circuit **and** Euler path exist. |
| **2** | Euler path only: start at one odd vertex and finish at the other. |
| **4 or more** | Neither exists. |

In these drawings, the number inside a circle is the **vertex ID**; `d` is its **degree**. Every graph shown is connected.

![Three examples: a square has degrees 2,2,2,2 and a circuit; a chain has degrees 1,2,2,1 and an open Euler path; a star has degrees 3,1,1,1 and neither.](../assets/euler/degree-cases.svg)

- **Square:** `0 → 1 → 2 → 3 → 0` uses all four edges once and returns to 0.
- **Chain:** `0 → 1 → 2 → 3` uses all three edges once; vertices 0 and 3 are the odd endpoints.
- **Star:** try `1 → 0 → 2`. You are stuck at 2 while edge 0–3 is still unused. Reaching it would require repeating an edge.

### Why does this rule work?

At an intermediate visit, **arriving uses one edge and leaving uses another**. Edges are used in pairs. An odd-degree vertex has one edge left unpaired, so it must be a start or finish. One open Euler walk has only two endpoints.

For an Euler circuit, the first departure pairs with the final arrival too. Every vertex therefore needs an even degree.

Why can the final odd count only be 0, 2, 4, …? Each edge contributes 1 to both endpoints, so the degree sum is even. Odd degrees must occur in pairs to keep that sum even. For the chain, degrees `[1,2,2,1]` sum to 6, but **the odd count is 2**, not 6.

## 3. Data structures: what the code remembers

| Variable | Type and starting value | Meaning |
| --- | --- | --- |
| `vertices`, `edges` | `int`, read from input | Counts of vertices and input edges. IDs run from 0 to `vertices - 1`. |
| `graph[u][v]` | `int` matrix, all 0 | 1 if edge u–v exists; otherwise 0. Set both `[u][v]` and `[v][u]` for an undirected edge. |
| `degree[u]` | `int` array, all 0 | Number of edges touching u, calculated by adding its matrix row. |
| `odd_count` | `int`, initially 0 | Number of vertices whose degree is odd. |
| `visited[v]` | `bool` array, all `false` | Has connectivity DFS reached v? It does not track used edges. |
| `start` | `int`, initially −1 | First vertex with an edge. −1 means “not found yet.” |

`int` stores whole-number IDs and counts; `bool` stores yes/no. `{}` initializes integer arrays to 0 and boolean arrays to `false`. Counts start at zero because nothing has been counted yet. The arrays have capacity 100; loops use the actual vertex count.

## 4. Functions: what each one does

### `dfs(u, visited)` — mark reachable vertices

Mark u as visited, then scan its matrix row. Follow an edge only if its other endpoint is unvisited:

```cpp
if (graph[u][v] == 1 && !visited[v]) dfs(v, visited);
```

`&&` means **both**: an edge exists **and** v has not been reached. `!` means NOT. Marking before recursion prevents endlessly going 0 → 1 → 0 → 1. Each recursive call finishes its exploration, then returns to the paused row scan.

`visited` is shared across calls; `void` means the function updates it without returning a value. This DFS checks **connectivity**, not an Euler route. Visiting each vertex once is enough for that check.

### `connected(degree)` — check that no edges are out of reach

1. Find the first vertex with `degree[v] > 0`, store it in `start`, and `break` out of the search.
2. If `start == -1`, there are no edges. Return `true`: this program accepts an empty walk.
3. Otherwise create an all-false `visited` array and call `dfs(start, visited)`.
4. If a vertex has an edge but was not reached, return `false`:

```cpp
if (degree[v] > 0 && !visited[v]) return false;
```

If no vertex fails that check, return `true`. The `bool` result is a yes/no answer. `const int degree[]` means this helper may read the degree array but cannot change its entries.

We do not always start DFS at 0: it might be isolated. This `start` is for checking reachability, not choosing an Euler-path endpoint.

### `detect_euler()` — count degrees and choose the result

For each row u, add its 0/1 entries into `degree[u]`. Then check:

```cpp
if (degree[u] % 2 == 1) odd_count++;
```

`%` gives the remainder: `3 % 2 = 1` is odd; `2 % 2 = 0` is even. `++` adds **one vertex** to the count. Check after the entire row is summed.

Finally, check connectivity first, then use the 0/2/more-than-2 rule. `main()` reads and validates the graph, fills the matrix, and calls `detect_euler()`.

### Why these loop conditions?

| Condition | Meaning |
| --- | --- |
| `i < edges` when reading input | Read exactly the given number of edge records. |
| `v < vertices` when scanning a row | Check IDs 0 through `vertices - 1`; `vertices` itself is not a valid index. |
| `degree[v] > 0 && !visited[v]` | Fail only if v has an edge **and** cannot be reached. An isolated vertex is harmless. |
| `!connected(degree)` | If connectivity fails, print neither—even if every degree is even. |

## 5. Algorithm in pseudocode

`←` means assignment; V is the number of vertices; `MOD` means remainder. `connected()` is the helper explained above.

```text
DETECT_EULER:
    degree[0..V-1] ← 0
    odd_count ← 0
    PRINT the degree-table heading

    FOR u FROM 0 TO V-1:
        FOR v FROM 0 TO V-1:
            degree[u] ← degree[u] + graph[u][v]
        IF degree[u] MOD 2 = 1:
            odd_count ← odd_count + 1
        PRINT u, degree[u]

    IF connected(degree) = false:
        PRINT "Neither"
    ELSE IF odd_count = 0:
        PRINT "Euler circuit exists"
        PRINT "Euler path exists"
    ELSE IF odd_count = 2:
        PRINT "Euler path exists, but Euler circuit does not"
    ELSE:
        PRINT "Neither"
```

## 6. Complete walkthrough: the square

Use the square on the left of the illustration. This is the experiment's [sample input](../../examples/experiment_11.in):

```text
4 4
0 1
1 2
2 3
3 0
```

### Step 1: build the matrix

There are 4 vertices and 4 edges. For edge 0–1, write 1 at both `[0][1]` and `[1][0]`. After all four edges:

```text
       Column v
       0 1 2 3
Row 0  0 1 0 1
Row 1  1 0 1 0
Row 2  0 1 0 1
Row 3  1 0 1 0
```

### Step 2: add each row and count odd degrees

Start with `degree = [0,0,0,0]` and `odd_count = 0`.

| Row finished | Row sum | `degree` afterward | `odd_count` |
| ---: | --- | --- | ---: |
| 0 | 0+1+0+1 = 2 | `[2,0,0,0]` | 0 |
| 1 | 1+0+1+0 = 2 | `[2,2,0,0]` | 0 |
| 2 | 0+1+0+1 = 2 | `[2,2,2,0]` | 0 |
| 3 | 1+0+1+0 = 2 | `[2,2,2,2]` | 0 |

Every degree is even. We still need to check connectivity.

### Step 3: trace DFS and the visited array

`degree[0] > 0`, so choose `start = 0`. DFS tries neighbor IDs in increasing order.

| Action | `visited`, ordered 0–3 |
| --- | --- |
| Initialize | `[false,false,false,false]` |
| Enter `dfs(0)`; mark 0 | `[true,false,false,false]` |
| Follow 0–1; mark 1 | `[true,true,false,false]` |
| At 1, skip visited 0; follow 1–2 | `[true,true,true,false]` |
| At 2, skip visited 1; follow 2–3 | `[true,true,true,true]` |
| At 3, both neighbors 0 and 2 are visited; return | Unchanged |

Calls return through 2, 1, then 0. When 0 resumes its row, v=2 has no edge and v=3 is already visited. At v=4, `4 < 4` is false and the scan ends.

Every vertex with an edge was visited, so `connected()` returns `true`.

### Step 4: choose and verify the answer

Connectivity passes and `odd_count == 0`, so the complete output is:

```text
Vertex  Degree
0  2
1  2
2  2
3  2
Euler circuit exists
Euler path exists
```

Check the route **0 → 1 → 2 → 3 → 0**: all four edges appear once, and start equals finish. This verifies the result; the program prints only the decision, not this route.

## 7. What changes in the other cases?

| Graph | Degrees | Connectivity | Result and reason |
| --- | --- | --- | --- |
| Chain: 0–1, 1–2, 2–3 | `[1,2,2,1]` | All reached | **Path only.** Two odd endpoints, 0 and 3. |
| Star: 0–1, 0–2, 0–3 | `[3,1,1,1]` | All reached | **Neither.** Four odd vertices need more than two endpoints. |
| Separate triangles: 0–1–2–0 and 3–4–5–3 | `[2,2,2,2,2,2]` | From 0, only 0,1,2 reached | **Neither.** Zero odd vertices cannot fix disconnected edges. |
| Triangle 1–2–3–1; vertex 0 isolated | `[0,2,2,2]` | Start at 1; only 0 remains unvisited | **Circuit and path.** Vertex 0 has no edge to cover. |
| Three vertices, no edges | `[0,0,0]` | `start` stays −1; skip DFS | **Circuit and path**, using this program's empty-walk convention. |

For the chain, `odd_count` changes **0 → 1 → 1 → 1 → 2** as we inspect vertices 0,1,2,3. A temporary odd count of 1 is fine; the decision uses the final count.

For the separate triangles, `visited = [true,true,true,false,false,false]`. At vertex 3, `degree[3] > 0 && !visited[3]` is true, so connectivity fails before the degree-based success branches.

## 8. Run the experiment

From the repository root:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_11_euler.cpp -o build/experiment_11_euler
./build/experiment_11_euler < examples/experiment_11.in
```

The input must be a simple undirected graph: no self-loops or repeated edges. The 0/1 matrix stores whether an edge exists, not multiple copies of it. The program accepts 1–100 vertices.

With a V×V matrix, degree counting and DFS each take O(V²) time. Matrix storage is O(V²), with O(V) extra arrays and recursive-call space, within the fixed capacities.

**Explain it aloud:** “First check that all edges are reachable. Then count odd-degree vertices: zero means circuit and path, two means path only, and more than two means neither. This works because arrivals and departures use edges in pairs.”
