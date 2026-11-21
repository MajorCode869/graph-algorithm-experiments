# Experiment 9: Prim's algorithm, from input to output

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_09_prims.cpp)

[Flowchart to draw](../flowcharts/README.md#prim) · [Postgraduate questions](../mcq/questions.md) · [Explained answers](../mcq/answers.md)

## 1. Understand the problem

Imagine connecting five houses with cables. Every house must be connected to the others, and we want the smallest total cable cost. A minimum spanning tree (MST) does this without any cycle. For five vertices it has four edges.

Prim begins with one house and keeps choosing the cheapest cable joining its growing network to a house outside it.

```mermaid
graph LR
    v0[0] ---|2| v1[1]
    v0 ---|6| v3[3]
    v1 ---|3| v2[2]
    v1 ---|8| v3
    v1 ---|5| v4[4]
    v2 ---|7| v4
    v3 ---|9| v4
```

The input begins with `5`, followed by a symmetric weight matrix and the start vertex `0`. `INF` means no cable exists; zero on the diagonal means staying at the same vertex costs nothing.

## 2. What the arrays mean

| Variable | Meaning |
| --- | --- |
| `in_mst[v]` | Has house v joined our network? |
| `key[v]` | Cheapest known single cable connecting v to the current network |
| `parent[v]` | The already-connected house at the other end of that cable |

`parent[v] = -1` initially means no connecting edge is recorded. The starting vertex never needs a parent edge.

## 3. Algorithm

### Pseudocode

V is the number of vertices; `←` means assignment; INF means no known connection. Start with the validated undirected weight matrix and a valid start. `find_min_key` scans the offers in `key`, not the graph; Prim updates those offers from the graph afterward.

```text
FIND_MIN_KEY(key, in_mst):
    best ← -1
    smallest ← INF
    FOR v FROM 0 TO V-1:
        IF in_mst[v] = false AND key[v] < smallest:
            smallest ← key[v]
            best ← v
    RETURN best

PRIM(start):
    key[0..V-1] ← INF
    parent[0..V-1] ← -1
    in_mst[0..V-1] ← false
    key[start] ← 0

    REPEAT V times:
        u ← FIND_MIN_KEY(key, in_mst)
        IF u = -1:
            PRINT "Disconnected: no spanning tree"
            RETURN
        in_mst[u] ← true
        FOR v FROM 0 TO V-1:
            IF in_mst[v] = false AND graph[u][v] < key[v]:
                key[v] ← graph[u][v]
                parent[v] ← u

    total ← 0
    FOR v FROM 0 TO V-1:
        IF v != start:
            PRINT parent[v], v, key[v]
            total ← total + key[v]
    PRINT total
```

Strict `<` keeps the lowest vertex ID on equal minimum keys and keeps the earlier parent on equal edge offers, matching the C++ code.

## 4. Complete dry run

Arrays are ordered by vertex `[0,1,2,3,4]`. A key is left in the array after its vertex joins, but that vertex is excluded from future selection.

| Stage | Vertices in tree | key | parent | Cost of selected tree edges |
| --- | --- | --- | --- | --- |
| Initialize | `{}` | `[0,INF,INF,INF,INF]` | `[-1,-1,-1,-1,-1]` | 0 |
| Add 0 | `{0}` | `[0,2,INF,6,INF]` | `[-1,0,-1,0,-1]` | 0 |
| Add 1 through 0–1 | `{0,1}` | `[0,2,3,6,5]` | `[-1,0,1,0,1]` | 2 |
| Add 2 through 1–2 | `{0,1,2}` | `[0,2,3,6,5]` | `[-1,0,1,0,1]` | 5 |
| Add 4 through 1–4 | `{0,1,2,4}` | `[0,2,3,6,5]` | `[-1,0,1,0,1]` | 10 |
| Add 3 through 0–3 | `{0,1,2,3,4}` | `[0,2,3,6,5]` | `[-1,0,1,0,1]` | 16 |

The cost column helps explain the selection; the C++ program computes `total` afterward while printing.

### Step 1: choose vertex 0

Only 0 has a finite key. Mark it in the tree. Edge 0–1 costs 2, so replace `key[1] = INF` with 2 and set `parent[1] = 0`. Edge 0–3 similarly sets key 6 and parent 0. There are no direct edges from 0 to 2 or 4.

### Step 2: choose vertex 1

Of the outside keys, 2 is smallest. The selected edge is 0–1. Inspect 1's edges:

- Vertex 0 is already in the tree: ignore it.
- Edge 1–2 costs 3: replace INF with 3, parent 1.
- Edge 1–3 costs 8: keep the existing cheaper key 6 and parent 0.
- Edge 1–4 costs 5: replace INF with 5, parent 1.

### Step 3: choose vertex 2

The outside keys are `2:3`, `3:6`, `4:5`. Choose 2 using edge 1–2. Its edge to 4 costs 7, which does not improve key 5. No array changes are needed beyond marking 2 in the tree.

### Step 4: choose vertex 4

Choose key 5 before key 6. Add edge 1–4. Its neighbors 1 and 2 are already in the tree. Edge 4–3 costs 9, worse than key 6, so 3 keeps parent 0.

### Step 5: choose vertex 3

Vertex 3 is the only one left. Add edge 0–3 of weight 6. Every neighbor is already included. We now have five vertices and four selected edges.

## 5. Produce and explain the answer

The printing loop visits vertices 1, 2, 3, 4 and reads their parents. It prints edges `0–1`, `1–2`, `0–3`, `1–4`. This differs from selection order only in the last two edges. The total is `2 + 3 + 6 + 5 = 16`.

`find_min_key()` implements “choose the cheapest available connection.” The condition `graph[u][v] < key[v]` implements “replace an offer only with a cheaper one.” It never adds the whole cost of the route to u: this is an MST algorithm, not a shortest-path algorithm.

Why is choosing the cheapest crossing edge safe? Imagine an optimal tree that does not use it. Adding this edge creates a cycle. That cycle includes another edge between the current tree and outside vertices; replacing that edge with the chosen cheapest one cannot increase the total. Thus a cheapest crossing edge can belong to an optimal solution.

Time is O(V²): V selections and row scans, each taking O(V). Matrix storage is O(V²), with O(V) additional arrays, within the fixed array limits.

**Teach it back:** Why does a disconnected graph cause `find_min_key` to return −1? Every remaining vertex has INF, so no edge can extend the tree. Why can zero-weight edges be used? The code reserves INF, not zero, for missing connections.

## Run the main example yourself

From the repository root, compile and run:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_09_prims.cpp -o build/experiment_09_prims
./build/experiment_09_prims < examples/experiment_09.in
```

Complete sample input:

```text
5
0 2 INF 6 INF
2 0 3 8 5
INF 3 0 INF 7
6 8 INF 0 9
INF 5 7 9 0
0
```

Expected output (trailing spaces are omitted):

```text
MST Edges:
Edge  Weight
0 - 1  2
1 - 2  3
0 - 3  6
1 - 4  5
Total MST Cost = 16
```

Before running, cover the final answer and predict each step on paper. Then explain one changed variable at a time using the walkthrough above.
