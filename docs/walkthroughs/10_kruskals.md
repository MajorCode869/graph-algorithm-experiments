# Experiment 10: Kruskal — watch edges get rejected

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_10_kruskals.cpp) · [Flowchart](../flowcharts/README.md#kruskal) · [MCQs](../mcq/questions.md)

Kruskal repeatedly asks: **“Do these two vertices already have a path between them using the edges I have selected?”** If yes, adding the candidate edge would close a cycle, so reject it. If no, accept it and merge their groups.

## First, understand what `parent` and `tree_rank` actually mean

**An explanation you can say aloud:**

> “Each vertex begins in its own group. As I accept edges, some groups become connected and join together. Every group has a representative. The parent array gives me a route to that representative, and find follows that route. If an edge's endpoints lead to the same representative, they are already connected, so I reject the edge. Otherwise I accept it and merge their groups. Rank helps me choose how to merge the groups so finding representatives stays quick.”

The code keeps track of **two different structures**:

| Structure | What its connections mean | Where the code stores it |
| --- | --- | --- |
| Selected graph edges | Real edges we have accepted toward the MST | `selected[]` |
| Disjoint-set parent trees | Internal links used to look up which group a vertex belongs to | `parent[]`, with `tree_rank[]` helping merges |

“Disjoint sets” means groups that do not overlap: each vertex belongs to exactly one group. Here, each group is a connected component of the edges selected so far. The word **tree** in `tree_rank` refers to these internal parent trees, not the MST we are building.

### A. `parent[v]`: where do I go next to find my group representative?

The declaration is:

```cpp
int parent[MAX_VERTICES];
```

It is an `int` array because each entry stores a whole-number **vertex ID**. For example, `parent[3] = 2` means “from vertex 3, follow the parent link to vertex 2.” Vertex 2 might itself have a parent, so one lookup does not always reach the representative.

```text
Vertex:    0  1  2  3
parent:   [0, 0, 0, 2]

From 3, follow: 3 → 2 → 0
From 1, follow: 1 → 0
At 0: parent[0] = 0, so stop here.
```

Vertex 0 is the **root**, also called the **representative**, because it is its own parent. All four vertices above belong to the same group: their parent chains end at 0. The representative is just the group's identifier; it need not be its cheapest or smallest-numbered vertex.

This explains the initialization:

```cpp
parent[v] = v;
```

Initially each vertex is alone, so it represents itself. For five vertices, initialize `[0,1,2,3,4]`, not `[0,0,0,0,0]`. The latter would incorrectly say that all vertices already belong to one group before any edges have been selected.

**How this differs from Prim:**

| Meaning | Prim | Kruskal |
| --- | --- | --- |
| `parent[2] = 0` | Records graph edge 0–2 as vertex 2's current best connection; after completion it is an MST edge | Vertex 2 points toward representative 0 in the group structure |
| Must edge 0–2 actually exist? | Yes | No |
| Can the pointers alone be printed as the MST? | Yes, after Prim finishes, excluding the start | No; print the actual edges in `selected[]` |

For example, Kruskal can select **0–1 and 1–2**, while its parents become `[0,0,0]`. The real selected path is 0–1–2; `parent[2] = 0` is an internal shortcut, not a newly selected edge 0–2.

### B. `find(v)`: follow those links all the way to the representative

This is the actual helper:

```cpp
int find(int v) {
    if (parent[v] != v) {
        parent[v] = find(parent[v]);
    }
    return parent[v];
}
```

Read it in this order:

1. **`parent[v] != v`** asks whether v still points to someone else. If it does, v is not the root yet.
2. **`find(parent[v])`** follows the chain until it reaches a vertex that points to itself.
3. **`parent[v] = ...`** remembers a direct link to the returned root. This shortcut is called **path compression**.
4. **`return parent[v]`** returns the representative's vertex ID.

Using the four-vertex parent array above, `find(3)` follows `3 → 2 → 0`, returns **0**, and updates `parent[3]` from 2 to 0. The next lookup can go directly `3 → 0`. Group membership and selected graph edges remain the same.

For cycle detection, compare **`find(u)` with `find(v)`**, not just `parent[u]` with `parent[v]`. In that example, before compression, `parent[1] = 0` and `parent[3] = 2` differ, even though both vertices belong to the same group represented by 0.

### C. `tree_rank[root]`: how should we attach two parent trees?

The declaration is:

```cpp
int tree_rank[MAX_VERTICES];
```

It is an `int` array because ranks are nonnegative whole numbers. Rank helps prevent long chains of parent links. Think of it as a **height bound** used to decide which representative should go on top when merging two groups.

It does **not** store an edge weight, the group's number of vertices, or the number of selected edges. After path compression, it may be larger than the actual current height; the code does not recalculate it.

Initialization is:

```cpp
tree_rank[v] = 0;
```

A singleton parent tree has one vertex and no links down to children, so its height and initial rank are zero.

`unite(u,v)` first calculates `root_u = find(u)` and `root_v = find(v)`. It compares the ranks **at those roots**, then applies these rules:

| Condition | Parent update | Rank update | Reason |
| --- | --- | --- | --- |
| Same root | None | None | Already one group |
| Rank of root_u is smaller | Attach root_u under root_v | None | The larger existing rank still bounds the merged height |
| Rank of root_u is larger | Attach root_v under root_u | None | Same idea, with root_u on top |
| Ranks are equal | This code attaches root_v under root_u | Increase root_u's rank by 1 | Adding one equally ranked tree below the other needs one extra level in the bound |

For example, merge singleton groups 0 and 1. Both ranks are 0, so the code sets `parent[1] = 0` and raises `tree_rank[0]` to 1. Next attach singleton 2, whose rank is 0, under root 0, whose rank is 1. Set `parent[2] = 0`, but **keep root 0's rank at 1**. The group grew from two vertices to three without becoming deeper.

In this implementation, a former root's stored rank is left in the array after it becomes a child. Future unions call `find()` first and use the current roots' ranks, so those old non-root values do not guide merging.

### D. Which variable answers which question?

| Code name | Plain-language question it answers |
| --- | --- |
| `edges[i]` | Which input edge am I considering now? |
| `edge.weight` | What would this edge cost if accepted? |
| `parent[v]` | Which vertex is the next link toward v's representative? |
| `find(v)` | What is v's final representative? |
| `tree_rank[root]` | Which root should go on top when these groups merge? |
| `selected[]` | Which actual graph edges have I accepted? |
| `count` | How many edges have I accepted? |
| `total` | What is the sum of their costs? |

**The crucial separation:** representatives decide whether an edge would create a cycle. Rank only helps merge the groups efficiently after an edge is accepted. We sort by **edge weight**, never by rank.

With those meanings in place, the main example below reaches the rejection branch **twice before the tree is complete**. Follow the same vertex positions in every drawing. The original handout example is linked at the end.

## 1. Read the graph correctly

![Input graph: vertices 0–4 and seven edges with individually labeled costs.](../assets/kruskal/00-input.svg)

- **Circles contain vertex IDs:** 0, 1, 2, 3, 4. These numbers are names, not prices.
- **Boxes on edges contain costs.** For example, the cable between vertices 1 and 3 costs 4.
- Edges are undirected: 0–1 and 1–0 describe the same connection.
- The curved edge from 2 to 4 has cost 7. It passes below vertex 3; it does **not** connect to vertex 3.

Our goal is to connect all five vertices with minimum total cost and no cycle. Five vertices require **four accepted edges**, not four examined edges.

The runnable input is [experiment_10_cycles.in](../../examples/experiment_10_cycles.in). It intentionally lists the edges out of order so that sorting has a visible purpose.

## 2. Sort by cost, not by vertex number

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

## 3. Initialize separate groups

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

## 4. Turn 1: accept 0–1, cost 1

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

## 5. Turn 2: accept 1–2, cost 2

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

## 6. Turn 3: REJECT 0–2, cost 3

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

## 7. Turn 4: accept 1–3, cost 4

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

## 8. Turn 5: REJECT 2–3, cost 5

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

## 9. Turn 6: accept 3–4, cost 6, then stop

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

The loop condition includes `count < vertices - 1`. It now tests `4 < 4`, which is false, so the loop ends.

**Edge 2–4, cost 7, is not examined in this execution.** It is not one of our two actual rejections. It would create a cycle if considered afterward, but the program has already stopped.

## 10. See the finished MST and the complete decision record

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

## 11. Match the rejection to the actual C++ code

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

## 12. Why the greedy choice is safe

We consider candidates cheapest first. A candidate within one selected component would create a cycle, so it cannot extend the forest. A candidate joining different components is a cheapest available connection across the corresponding cut: an optimal spanning tree can exchange a no-cheaper crossing edge for it. Repeating this produces an MST.

This explains why we reject 2–3 even though its cost 5 is below the existing route cost 6. A tree cannot keep all three edges of that triangle. The two earlier edges cost 2 and 4; replacing either with 5 would increase the selected cost.

Sorting costs O(E log E); initialization costs O(V); disjoint-set work costs O(E α(V)) amortized. Logical storage is O(V+E). The program reserves fixed-capacity arrays for the lab.

## 13. Path compression, separately from cycle rejection

This main example keeps the set trees shallow immediately. To see compression itself, start four singleton sets and perform:

| Operation | parent afterward | tree_rank afterward |
| --- | --- | --- |
| Initialize | `[0,1,2,3]` | `[0,0,0,0]` |
| `unite(0,1)` | `[0,0,2,3]` | `[1,0,0,0]` |
| `unite(2,3)` | `[0,0,2,2]` | `[1,0,1,0]` |
| `unite(0,2)` | `[0,0,0,2]` | `[2,0,1,0]` |
| `find(3)` | `[0,0,0,0]` | `[2,0,1,0]` |

`find(3)` follows `3 → 2 → 0`, then points 3 straight to 0. Rank is not recomputed after compression. In the main example, root 0's rank stays 1 because every later union attaches a rank-0 root beneath it.

## 14. Run this exact example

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

## 15. Explain it back without memorizing the table

1. Before turn 3, point to the selected path connecting 0 and 2. Which proposed edge closes the loop?
2. After rejecting that edge, why is the total still 3 rather than 6?
3. Before turn 5, why is `find(2) == find(3)` even though edge 2–3 was never selected?
4. Why is a candidate costing less than a whole existing route still rejected?
5. Why does the code stop after examining six edges rather than all seven?

Answers: the path is 0–1–2 and the proposed closing edge is 0–2; rejected edges add no cost; selected path 2–1–3 places both endpoints in one group; Kruskal minimizes a tree's total edge cost and must avoid a cycle; four accepted edges already connect all five vertices.
