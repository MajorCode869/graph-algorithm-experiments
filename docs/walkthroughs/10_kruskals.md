# Experiment 10: Kruskal's algorithm, from input to output

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_10_kruskals.cpp)

[Flowchart to draw](../flowcharts/README.md#kruskal) · [Postgraduate questions](../mcq/questions.md) · [Explained answers](../mcq/answers.md)

## 1. Understand the problem

As in Prim's experiment, connect all houses at the lowest total cable cost. Kruskal works from a globally sorted price list. It buys an edge only when the endpoints currently belong to separate connected groups.

This example uses the same five-vertex graph as [Prim's walkthrough](09_prims.md#1-understand-the-problem), entered as seven edge records instead of a matrix.

## 2. Understand disjoint sets

Each group has one representative, or root. A root is its own parent. Following parent pointers leads to that root.

| Function / variable | Meaning |
| --- | --- |
| `make_set(v)` | Start v in its own group, with rank 0 |
| `find(v)` | Return v's representative; shorten the parent chain on the way back |
| `unite(u,v)` | Merge two groups, keeping parent trees shallow |
| `tree_rank` | A bound used to choose which root goes on top; not the group size |
| `selected` | Edges bought for the MST; separate from disjoint-set parent pointers |

The `parent` array here does **not** describe the MST edges as it does in Prim. For example, `parent[2] = 0` can represent membership in 0's group even if the selected graph edge is 1–2.

## 3. Algorithm

1. Sort all edge records by ascending weight.
2. Make one separate set for each vertex.
3. Read the next cheapest edge u–v.
4. If `find(u) == find(v)`, skip it: a connecting path already exists.
5. Otherwise, select the edge, add its weight, and unite the groups.
6. Stop once V−1 edges have been selected or the price list ends.
7. If fewer than V−1 edges were selected, report that no spanning tree exists. Otherwise print the tree and total.

## 4. Sort and initialize

| Position | Edge | Weight |
| --- | --- | --- |
| 1 | 0–1 | 2 |
| 2 | 1–2 | 3 |
| 3 | 1–4 | 5 |
| 4 | 0–3 | 6 |
| 5 | 2–4 | 7 |
| 6 | 1–3 | 8 |
| 7 | 3–4 | 9 |

`stable_sort` preserves input order among equal-weight edges. Initially:

```text
vertex:     0 1 2 3 4
parent:     0 1 2 3 4
tree_rank:  0 0 0 0 0
groups:     {0} {1} {2} {3} {4}
count = 0, total = 0
```

## 5. Complete main-example dry run

The roots column gives representatives **before** merging; arrays give the state **after** merging.

| Edge | Roots | Decision | parent | tree_rank | Groups | count | total |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0–1, cost 2 | 0 and 1 | Select; equal ranks, attach 1 under 0 | `[0,0,2,3,4]` | `[1,0,0,0,0]` | `{0,1} {2} {3} {4}` | 1 | 2 |
| 1–2, cost 3 | 0 and 2 | Select; attach lower-rank root 2 under 0 | `[0,0,0,3,4]` | `[1,0,0,0,0]` | `{0,1,2} {3} {4}` | 2 | 5 |
| 1–4, cost 5 | 0 and 4 | Select; attach 4 under 0 | `[0,0,0,3,0]` | `[1,0,0,0,0]` | `{0,1,2,4} {3}` | 3 | 10 |
| 0–3, cost 6 | 0 and 3 | Select; attach 3 under 0 | `[0,0,0,0,0]` | `[1,0,0,0,0]` | `{0,1,2,3,4}` | 4 | 16 |

Four edges equals V−1, so the code stops here. It does not actually examine the remaining three edges in this run. If 2–4 were examined, both roots would be 0, so it would be rejected.

The root's rank stays 1 after the first union. Attaching rank-0 roots under a rank-1 root does not increase its rank. This corrects the rank table in the handout.

## 6. A second complete example: actually reject an edge

Input:

```text
4 5
0 1 1
1 2 2
0 2 3
2 3 4
0 3 9
```

| Edge | Groups before decision | Decision | Selected count | Total |
| --- | --- | --- | --- | --- |
| 0–1, cost 1 | `{0} {1} {2} {3}` | Select | 1 | 1 |
| 1–2, cost 2 | `{0,1} {2} {3}` | Select | 2 | 3 |
| 0–2, cost 3 | `{0,1,2} {3}` | Reject: path 0–1–2 already exists | 2 | 3 |
| 2–3, cost 4 | `{0,1,2} {3}` | Select; stop at V−1 edges | 3 | 7 |

Expected output:

```text
MST Edges:
Edge  Weight
0 - 1  1
1 - 2  2
2 - 3  4
Total MST Cost = 7
```

The last input edge, 0–3 of cost 9, is never needed.

## 7. See path compression separately

The main sample keeps trees shallow immediately, so use this small set-only example to see compression:

1. Start `parent = [0,1,2,3]`, ranks all zero.
2. `unite(0,1)` gives `[0,0,2,3]`, with root 0's rank 1.
3. `unite(2,3)` gives `[0,0,2,2]`, with root 2's rank 1.
4. `unite(0,2)` merges equal-rank roots: parents become `[0,0,0,2]`, and root 0's rank becomes 2.
5. `find(3)` follows `3 → 2 → 0`, then changes `parent[3]` directly to 0. Parents become `[0,0,0,0]`.

Rank is not reduced after compression. It remains a useful upper bound, even though the actual tree may now be shorter.

## 8. Why this works, and what to explain

Different representatives mean no selected-edge path connects the endpoints, so joining them cannot create a cycle. The cheapest available edge between groups is safe by the same exchange argument used for Prim: an optimal tree can swap a no-cheaper connecting edge for this one. Repeating this builds an MST.

Sorting costs O(E log E). Set operations take O(E α(V)) amortized time, where α grows extremely slowly. Initialization takes O(V). Logical storage is O(V+E); this lab reserves fixed-capacity arrays.

**Teach it back:** Why do we need disjoint sets? To quickly ask whether two vertices already belong to one connected group. Does a disjoint-set parent pointer have to be an original graph edge? No. How do we recognize a disconnected graph? We exhaust all edges before selecting V−1.

## Run the main example yourself

From the repository root, compile and run:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_10_kruskals.cpp -o build/experiment_10_kruskals
./build/experiment_10_kruskals < examples/experiment_10.in
```

Complete sample input:

```text
5 7
0 1 2
0 3 6
1 2 3
1 3 8
1 4 5
2 4 7
3 4 9
```

Expected output (trailing spaces are omitted):

```text
MST Edges:
Edge  Weight
0 - 1  2
1 - 2  3
1 - 4  5
0 - 3  6
Total MST Cost = 16
```

Before running, cover the final answer and predict each step on paper. Then explain one changed variable at a time using the walkthrough above.
