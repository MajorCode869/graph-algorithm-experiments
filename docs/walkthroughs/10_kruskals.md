# Experiment 10: Kruskal — watch edges get rejected

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_10_kruskals.cpp) · [Flowchart](../flowcharts/README.md#kruskal) · [MCQs](../mcq/questions.md)

Kruskal repeatedly asks: **“Do these two vertices already have a path between them using the edges I have selected?”** If yes, adding the candidate edge would close a cycle, so reject it. If no, accept it and merge their groups.

## Data structures: what we store

> “Each vertex starts in its own group. Accepting an edge joins two groups. If both endpoints already belong to the same group, reject the edge: it would create a cycle.”

| Data | Type | Meaning |
| --- | --- | --- |
| `Edge` | Struct | Keeps two `int` vertex IDs (`source`, `destination`) and a `long long` cost (`weight`) together. |
| `edges[]` | Array of `Edge` | Input graph edges, later sorted by cost. |
| `selected[]` | Array of `Edge` | Actual graph edges accepted into the MST. |
| `parent[]` | Array of `int` | Next vertex ID toward each group's representative (root). Initially `parent[v] = v`: every vertex is alone. |
| `tree_rank[]` | Array of `int` | Height bound for each root's parent tree, initially 0. Helps keep parent chains short; it is not edge cost or group size. |
| `count`, `total` | `int`, `long long` | Accepted-edge count and total cost, both initially 0. `long long` gives the sum more room. |

Parent IDs and ranks are whole numbers, so they use `int`. Rank describes the internal parent tree, not the MST; shortcuts can reduce its height without changing rank.

### How the parent array represents groups

Each entry tells us where to go next to reach the representative. A root points to itself. Setting one root's parent to another root joins their groups.

For example, suppose we join these two groups using root 0 as their shared representative:

```text
Before:                         After parent[2] = 0:
Vertex:  0  1  2  3              Vertex:  0  1  2  3
parent: [0, 0, 2, 2]             parent: [0, 0, 0, 2]

Group A: 1 → 0                  1 → 0
Group B: 3 → 2                  3 → 2 → 0
```

**Changing one root's parent joins the entire group.** Vertex 3's entry stays 2, but following its links now reaches 0. We do not need to update every member individually. Linking an arbitrary non-root could move only part of a group.

**Unlike Prim**, these parent links need not be real graph edges. `parent[2] = 0` records group membership; it does not select edge 2–0. Accepted edges go in `selected[]`.

### How the tree_rank array keeps parent chains short

`tree_rank[root]` helps choose **which root goes on top** when groups merge. A single vertex starts at rank `0`: there are no links below it. Height counts links, not vertices.

Continue the parent example above. Suppose both groups were built by joining two single vertices, giving roots 0 and 2 rank 1:

```text
Before:                         After joining root 2 under root 0:
Vertex:     0  1  2  3           Vertex:     0  1  2  3
parent:    [0, 0, 2, 2]          parent:    [0, 0, 0, 2]
tree_rank: [1, 0, 1, 0]          tree_rank: [2, 0, 1, 0]

1 → 0   (one link)               1 → 0
3 → 2   (one link)               3 → 2 → 0   (two links)
```

**Equal ranks:** putting one tree below the other adds a level, so root 0's rank increases from `1` to `2`.

**Different ranks:** now attach a new singleton 4 (rank `0`) under root 0 (rank `2`). Its path is just `4 → 0`; the longest path is still two links. Root 0's rank stays `2`.

Only **current roots' ranks** guide merging. The old `tree_rank[2] = 1` remains stored but is ignored because 2 is no longer a root. Later shortcuts may shorten paths without reducing rank, so rank remains a height bound, not necessarily the current height.

## Functions: how we use that data

### `make_set(v)`: initialize one group

This `void` helper sets `parent[v] = v` and `tree_rank[v] = 0`. Calling it once per vertex creates the separate groups described above.

### How `find()` works, before we use it

`find(v)` answers **“Which root represents v's group?”** Its input and result are `int` vertex IDs. It reads `parent[]`, not the graph.

```cpp
int find(int v) {
    if (parent[v] != v) {          // Not the root yet?
        parent[v] = find(parent[v]); // Find the parent's root; save it.
    }
    return parent[v];             // Return the root's ID.
}
```

Suppose `parent = [0,0,0,2]`. Trace `find(3)`:

| Call | What happens |
| --- | --- |
| `find(3)` | Parent is 2, so call `find(2)` and wait for its result. |
| `find(2)` | Parent is 0, so call `find(0)` and wait. |
| `find(0)` | Parent is itself: skip the `if` and return 0. This stops the recursion. |
| Return to `find(2)`, then `find(3)` | Each stores the returned 0 as its parent and returns 0. |

Result: **`find(3) = 0`**, and parents become `[0,0,0,0]`. The shortcut `3 → 0` is called **path compression**.

Compare roots, not immediate parents: before compression, vertices 1 and 3 have different parents (0 and 2), but both lead to root 0, so they are already connected.

### How `unite()` works, before we use it

`unite(u, v)` means **“Merge the groups containing u and v.”** Its inputs are `int` vertex IDs; `void` means it updates the arrays without returning a value.

```cpp
void unite(int u, int v) {
    int root_u = find(u); // Get each group's representative.
    int root_v = find(v);

    if (root_u == root_v) return; // Already one group: stop.

    if (tree_rank[root_u] < tree_rank[root_v]) {
        parent[root_u] = root_v;  // Lower rank goes under higher rank.
    } else if (tree_rank[root_u] > tree_rank[root_v]) {
        parent[root_v] = root_u;  // Same rule, opposite direction.
    } else {
        parent[root_v] = root_u;  // Equal ranks: this code chooses root_u.
        tree_rank[root_u]++;      // Allow one extra level.
    }
}
```

Start with three separate vertices: `parent = [0,1,2]`, `tree_rank = [0,0,0]`.

| Call after accepting an edge | Decision | Arrays afterward |
| --- | --- | --- |
| `unite(0,1)` | Roots 0 and 1 have equal rank. Put 1 under 0; raise rank 0 to 1. | Parents `[0,0,2]`; ranks `[1,0,0]` |
| `unite(1,2)` | `find(1)` returns 0. Root 2 has lower rank, so put 2 under 0. No rank increase. | Parents `[0,0,0]`; ranks `[1,0,0]` |

Now edge 0–2 is rejected because both endpoints have root 0: path 0–1–2 already exists. Kruskal skips `unite()` for rejected edges. The helper's same-root check also makes repeated merges harmless.

### Why rank helps: the same merges, less work

**Rank helps future `find()` calls follow fewer parent links.** Kruskal can still find the correct MST without rank, but careless merges can create long chains.

Start with five separate vertices. Compare our rank rule with a simpler rule: **always put the second root under the first**, using `parent[root_v] = root_u`. Both versions still use `find()` with path compression.

| Merge | Always attach second root under first | Use rank (our code) |
| --- | --- | --- |
| `unite(0,1)` | Set `parent[1] = 0`. | Same; equal ranks make root 0's rank become 1. |
| `unite(2,0)` | Set `parent[0] = 2`. The existing group goes under newcomer 2. | Root 2 has rank 0; root 0 has rank 1. Set `parent[2] = 0`. |
| `unite(3,2)` | Set `parent[2] = 3`. The chain grows again. | `find(2)` returns 0. Put singleton 3 under root 0. |
| `unite(4,3)` | Set `parent[3] = 4`. The chain grows again. | `find(3)` returns 0. Put singleton 4 under root 0. |

The internal parent links now look like this (these are **not graph edges**):

```text
Without rank:                  With rank:
1 → 0 → 2 → 3 → 4              1 → 0
                               2 → 0
                               3 → 0
                               4 → 0

Vertex:  0  1  2  3  4         Vertex:     0  1  2  3  4
parent: [2, 0, 3, 4, 4]        parent:    [0, 0, 0, 0, 0]
                               tree_rank: [1, 0, 0, 0, 0]
```

Now ask for `find(1)`:

- **Without rank:** follow `1 → 0 → 2 → 3 → 4`: **4 links** to reach root 4.
- **With rank:** follow `1 → 0`: **1 link** to reach root 0.

Both answers correctly identify the shared group. Rank keeps the existing tree under root 0 and places each singleton below it, so the tree stays one link deep even as it grows.

**Doesn't path compression already fix this?** Yes, but that first lookup must traverse the long chain before it can save shortcuts. Rank helps prevent long chains during merging; path compression shortens paths when they are visited. They work together.

### `cheaper(a, b)` and `kruskal(...)`: put the pieces together

`cheaper` returns whether edge a costs less than edge b; sorting uses this comparison. `kruskal` sorts the edges, initializes groups, then checks each candidate with `find()`. Different roots mean accept the edge, update `selected[]`, `count`, and `total`, and call `unite()`. Equal roots mean reject it. Stop after accepting V−1 edges; if the edges run out sooner, the graph is disconnected.

#### Why does the loop have two conditions?

```cpp
for (int i = 0; i < edge_count && count < vertices - 1; i++)
```

Read it as: **“An input edge remains AND the spanning tree is unfinished.”**

| Part | Why it is needed |
| --- | --- |
| `i = 0` | Start with the first sorted edge; array indexes start at 0. |
| `i < edge_count` | Only read valid input edges: indexes 0 through `edge_count - 1`. |
| `count < vertices - 1` | Stop once we have accepted enough edges to connect all vertices. Each accepted edge merges two groups; V−1 merges reduce V groups to one. |
| `&&` | Both conditions must be true to continue. |
| `i++` | Move to the next candidate, even when the current edge is rejected. |

**`i` tracks examined candidates; `count` tracks accepted edges only.** They can differ because of rejections.

**Example A — finish before using every edge.** Four vertices need three accepted edges. Suppose these five edges are sorted by the costs shown:

| `i` | Edge | Cost | Decision | `count` afterward |
| ---: | --- | ---: | --- | ---: |
| 0 | 0–1 | 1 | Accept | 1 |
| 1 | 1–2 | 2 | Accept | 2 |
| 2 | 0–2 | 3 | Reject: cycle | 2 |
| 3 | 2–3 | 4 | Accept | 3 |
| 4 | 0–3 | 5 | Not examined: loop has stopped | 3 |

Before processing index 4, the condition is `4 < 5 && 3 < 3`: **true AND false**, so stop. The tree is complete.

**Example B — run out of edges before finishing.** Four vertices have only edges 0–1 and 2–3. After accepting both, `i = 2` and `count = 2`. The condition is `2 < 2 && 2 < 3`: **false AND true**, so stop. The first condition prevents reading beyond the input; the check after the loop, `count != vertices - 1`, reports that the graph is disconnected.

## Algorithm in pseudocode

V is the vertex count, E is the input edge count, and `←` means assignment. `make_set`, `find`, and `unite` are the helpers explained above. Start with the validated edge list.

```text
KRUSKAL:
    SORT edges by increasing weight, preserving input order for ties
    FOR v FROM 0 TO V-1:
        make_set(v)                         // parent[v]=v; tree_rank[v]=0.
    selected ← empty list
    count ← 0
    total ← 0
    i ← 0

    WHILE i < E AND count < V-1:
        edge ← edges[i]
        IF find(edge.source) != find(edge.destination):
            APPEND edge TO selected
            count ← count + 1
            total ← total + edge.weight
            unite(edge.source, edge.destination)
        // Otherwise reject: selected edges, count, and total stay unchanged.
        i ← i + 1                          // Advance even after rejection.

    IF count != V-1:
        PRINT "Disconnected: no spanning tree"
        RETURN
    PRINT selected edges and total
```

`selected` is written as a list here; the C++ code stores its entries in an array. A rejected edge can still cause parent shortcuts inside `find()`, but it never merges groups or contributes to the MST cost.

## Worked example: follow the code

### 1. Read the graph correctly

![Input graph: vertices 0–4 and seven edges with individually labeled costs.](../assets/kruskal/00-input.svg)

- **Circles contain vertex IDs:** 0, 1, 2, 3, 4. These numbers are names, not prices.
- **Boxes on edges contain costs.** For example, the cable between vertices 1 and 3 costs 4.
- Edges are undirected: 0–1 and 1–0 describe the same connection.
- The curved edge from 2 to 4 has cost 7. It passes below vertex 3; it does **not** connect to vertex 3.

Our goal is to connect all five vertices with minimum total cost and no cycle. Five vertices require **four accepted edges**, not four examined edges.

The runnable input is [experiment_10_cycles.in](../../examples/experiment_10_cycles.in). It intentionally lists the edges out of order so that sorting has a visible purpose.

### 2. Sort by cost, not by vertex number

After `stable_sort(edges, edges + edge_count, cheaper)`, the candidate order is:

| Turn | Edge | Cost |
| --- | --- | ---: |
| 1 | 0–1 | 1 |
| 2 | 1–2 | 2 |
| 3 | 0–2 | 3 |
| 4 | 1–3 | 4 |
| 5 | 2–3 | 5 |
| 6 | 3–4 | 6 |
| 7 | 2–4 | 7 |

Sorting does not mean we accept every edge in this order. It tells us which edge to **consider** next. Every candidate must still pass the cycle check.

In the drawings below, **solid green means selected**, **dashed red means rejected**, and **thin gray means not examined yet**. The labels and line styles preserve the distinction when printed without color. Rejected lines remain visible only as a record of the decision; they are never part of the selected tree.

### 3. Initialize separate groups

Before buying any cables, every vertex is alone:

```text
Groups:     {0}  {1}  {2}  {3}  {4}
Vertex:      0    1    2    3    4
parent:     [0,   1,   2,   3,   4]
tree_rank:  [0,   0,   0,   0,   0]
count = 0
 total = 0
```

`find(v)` returns the representative of v's group. Initially `find(2) = 2`, because 2 represents itself. Accepting an edge calls `unite()` to join groups. Rejecting an edge does not call `unite()`.

### 4. Turn 1: accept 0–1, cost 1

![Turn 1: edge 0–1 is selected; the other edges are not examined. One accepted edge, total cost 1.](../assets/kruskal/01-accept.svg)

The endpoints belong to different groups:

```text
find(0) = 0
find(1) = 1
0 != 1 → true → enter the acceptance block
```

There is no selected path between 0 and 1 yet. Accept the edge, add its cost, and unite the groups:

```text
Selected:   {0–1}
Groups:     {0,1}  {2}  {3}  {4}
parent:     [0,0,2,3,4]
tree_rank:  [1,0,0,0,0]
count:      0 → 1
 total:     0 + 1 = 1
```

Both roots had rank 0. The code attaches root 1 under root 0 and raises root 0's rank to 1.

### 5. Turn 2: accept 1–2, cost 2

![Turn 2: selected edges 0–1 and 1–2 form the path 0–1–2. Two accepted edges, total cost 3.](../assets/kruskal/02-accept.svg)

`find(1)` follows its parent to 0. Vertex 2 is still in its own group:

```text
find(1) = 0
find(2) = 2
0 != 2 → true → accept
```

Selecting 1–2 extends the existing group to vertex 2:

```text
Selected:   {0–1, 1–2}
Groups:     {0,1,2}  {3}  {4}
parent:     [0,0,0,3,4]
tree_rank:  [1,0,0,0,0]
count:      1 → 2
 total:     1 + 2 = 3
```

The graph edge we selected is **1–2**. The set pointer `parent[2] = 0` merely places 2 in the group represented by 0. A disjoint-set parent pointer is not necessarily a selected graph edge.

### 6. Turn 3: REJECT 0–2, cost 3

![Turn 3: rejected edge 0–2 is dashed red. Solid selected edges 0–1 and 1–2 already connect its endpoints. Count stays 2; total stays 3.](../assets/kruskal/03-reject.svg)

This is the first key decision. We already selected the path:

```text
0 ──cost 1── 1 ──cost 2── 2
```

If we added the proposed edge 0–2, we could go around a closed loop:

```text
0 → 1 → 2 → 0
    selected    proposed closing edge: 2–0
```

The code detects that existing connectivity through representatives:

```text
find(0) = 0
find(2) = 0
0 != 0 → false → skip the acceptance block
```

**Rejecting means we do not insert the edge, do not add its cost, and do not merge groups.** We reject it *before* putting a cycle into the selected graph.

```text
Selected:   {0–1, 1–2}             unchanged
Groups:     {0,1,2}  {3}  {4}       unchanged
parent:     [0,0,0,3,4]            unchanged in this example
count:      2 → 2                  no accepted edge added
 total:     3 → 3                  do NOT add the rejected cost 3
```

The edge index `i` still advances to the next candidate. We have **examined three edges but accepted only two**. Vertices 3 and 4 remain disconnected, so we must continue.

This test is about an existing path, not about price equality. The fact that the existing path also costs 3 here is coincidental; equal representatives would cause rejection even if the two costs differed.

### 7. Turn 4: accept 1–3, cost 4

![Turn 4: edge 1–3 is accepted, connecting vertex 3 to the selected component. The rejected 0–2 remains dashed. Three accepted edges, total cost 7.](../assets/kruskal/04-accept.svg)

Vertex 1 belongs to the group represented by 0. Vertex 3 is still separate:

```text
find(1) = 0
find(3) = 3
0 != 3 → true → accept
```

Now:

```text
Selected:   {0–1, 1–2, 1–3}
Groups:     {0,1,2,3}  {4}
parent:     [0,0,0,0,4]
tree_rank:  [1,0,0,0,0]
count:      2 → 3
 total:     3 + 4 = 7
```

Only vertex 4 remains outside the connected group. We still need one more accepted edge.

### 8. Turn 5: REJECT 2–3, cost 5

![Turn 5: edge 2–3 is rejected and drawn dashed red. The selected path 2–1–3 already connects its endpoints. Count stays 3; total stays 7.](../assets/kruskal/05-reject.svg)

The two endpoints already have this path in the selected graph:

```text
2 ──cost 2── 1 ──cost 4── 3
```

Adding edge 2–3 would close the cycle:

```text
2 → 1 → 3 → 2
```

Both endpoints have the same representative:

```text
find(2) = 0
find(3) = 0
0 != 0 → false → reject
```

The candidate costs 5; the existing path costs 2+4=6. **We still reject it.** Kruskal is building a minimum-total-cost tree, not trying to replace every indirect route with a cheaper direct route. This candidate is heavier than either individual edge on the existing path, and adding it would create a cycle.

```text
Selected:   {0–1, 1–2, 1–3}        unchanged
Groups:     {0,1,2,3}  {4}         unchanged
parent:     [0,0,0,0,4]            unchanged in this example
count:      3 → 3
 total:     7 → 7                  do NOT add the rejected cost 5
```

We have now examined five edges, accepted three, and rejected two. Keep going: vertex 4 is still separate.

### 9. Turn 6: accept 3–4, cost 6, then stop

![Turn 6: edge 3–4 joins the final vertex. Four accepted edges connect all five vertices for total cost 13. Edge 2–4 of cost 7 remains unexamined.](../assets/kruskal/06-accept.svg)

```text
find(3) = 0
find(4) = 4
0 != 4 → true → accept
```

After `unite(3,4)`:

```text
Selected:   {0–1, 1–2, 1–3, 3–4}
Groups:     {0,1,2,3,4}
parent:     [0,0,0,0,0]
tree_rank:  [1,0,0,0,0]
count:      3 → 4
 total:     7 + 6 = 13
```

The loop condition includes `count < vertices - 1`. It now tests `4 < 4`, which is false, so the loop ends. See [why the loop has two conditions](#why-does-the-loop-have-two-conditions) for both stopping cases.

**Edge 2–4, cost 7, is not examined in this execution.** It is not one of our two actual rejections. It would create a cycle if considered afterward, but the program has already stopped.

### 10. See the finished MST and the complete decision record

![Final minimum spanning tree: 0–1 of cost 1, 1–2 of cost 2, 1–3 of cost 4, and 3–4 of cost 6. Total cost 13.](../assets/kruskal/07-final-mst.svg)

| Turn | Candidate edge | Cost | Representatives before decision | Result | Accepted count afterward | Total afterward |
| --- | --- | ---: | --- | --- | ---: | ---: |
| 1 | 0–1 | 1 | 0 and 1 | Accept: join separate groups | 1 | 1 |
| 2 | 1–2 | 2 | 0 and 2 | Accept: add vertex 2 | 2 | 3 |
| 3 | 0–2 | 3 | 0 and 0 | **Reject: would close 0–1–2–0** | **2** | **3** |
| 4 | 1–3 | 4 | 0 and 3 | Accept: add vertex 3 | 3 | 7 |
| 5 | 2–3 | 5 | 0 and 0 | **Reject: would close 2–1–3–2** | **3** | **7** |
| 6 | 3–4 | 6 | 0 and 4 | Accept: complete the tree | 4 | 13 |
| — | 2–4 | 7 | Not checked | Not examined: loop has stopped | 4 | 13 |

We considered six candidates to obtain four accepted edges. The two rejected costs are absent from the total:

```text
MST cost = 1 + 2 + 4 + 6 = 13
```

### 11. Match the rejection to the actual C++ code

```cpp
if (find(edge.source) != find(edge.destination)) {
    selected[count++] = edge;
    total += edge.weight;
    unite(edge.source, edge.destination);
}
```

There is no explicit `else` because rejecting requires no update to the selected edges, total, or grouping. If the condition is false, C++ skips the whole block, then the `for` loop increments `i`.

| Name | Meaning during this example |
| --- | --- |
| `i` | Index of the sorted edge being examined, including rejected edges |
| `count` | Number of accepted edges only |
| `total` | Sum of accepted weights only |
| `selected` | Actual graph edges forming the growing forest/tree |
| `parent` | Internal group pointers; not the selected graph edges |
| `tree_rank` | Root-merging aid; not a weight or group size |

A rejected edge is still present in the input `edges` array, but is never copied into `selected`. The program prints only the final MST; the rejection diagrams and tables expose the decisions made inside its loop.

One subtlety: `find()` may compress parent pointers even when a candidate is rejected. That does **not** change group membership. Our particular example already has direct pointers to root 0, so those calls leave its parent array unchanged.

### 12. Why the greedy choice is safe

We consider candidates cheapest first. A candidate within one selected component would create a cycle, so it cannot extend the forest. A candidate joining different components is a cheapest available connection across the corresponding cut: an optimal spanning tree can exchange a no-cheaper crossing edge for it. Repeating this produces an MST.

This explains why we reject 2–3 even though its cost 5 is below the existing route cost 6. A tree cannot keep all three edges of that triangle. The two earlier edges cost 2 and 4; replacing either with 5 would increase the selected cost.

Sorting costs O(E log E); initialization costs O(V); disjoint-set work costs O(E α(V)) amortized. Logical storage is O(V+E). The program reserves fixed-capacity arrays for the lab.

### 13. Path compression, separately from cycle rejection

This main example keeps the set trees shallow immediately. To see compression itself, start four singleton sets and perform:

| Operation | parent afterward | tree_rank afterward |
| --- | --- | --- |
| Initialize | `[0,1,2,3]` | `[0,0,0,0]` |
| `unite(0,1)` | `[0,0,2,3]` | `[1,0,0,0]` |
| `unite(2,3)` | `[0,0,2,2]` | `[1,0,1,0]` |
| `unite(0,2)` | `[0,0,0,2]` | `[2,0,1,0]` |
| `find(3)` | `[0,0,0,0]` | `[2,0,1,0]` |

`find(3)` follows `3 → 2 → 0`, then points 3 straight to 0. Rank is not recomputed after compression. In the main example, root 0's rank stays 1 because every later union attaches a rank-0 root beneath it.

### 14. Run this exact example

From the repository root:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_10_kruskals.cpp -o build/experiment_10_kruskals
./build/experiment_10_kruskals < examples/experiment_10_cycles.in
```

Complete input, deliberately unsorted:

```text
5 7
2 4 7
0 2 3
3 4 6
0 1 1
2 3 5
1 3 4
1 2 2
```

Expected output:

```text
MST Edges:
Edge  Weight
0 - 1  1
1 - 2  2
1 - 3  4
3 - 4  6
Total MST Cost = 13
```

The original handout input remains available as [experiment_10.in](../../examples/experiment_10.in), with its [expected output](../../examples/experiment_10.out) and total cost 16. It is a separate example; it completes before any candidate is rejected.

### 15. Explain it back without memorizing the table

1. Before turn 3, point to the selected path connecting 0 and 2. Which proposed edge closes the loop?
2. After rejecting that edge, why is the total still 3 rather than 6?
3. Before turn 5, why is `find(2) == find(3)` even though edge 2–3 was never selected?
4. Why is a candidate costing less than a whole existing route still rejected?
5. Why does the code stop after examining six edges rather than all seven?

Answers: the path is 0–1–2 and the proposed closing edge is 0–2; rejected edges add no cost; selected path 2–1–3 places both endpoints in one group; Kruskal minimizes a tree's total edge cost and must avoid a cycle; four accepted edges already connect all five vertices.
