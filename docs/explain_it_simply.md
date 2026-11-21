# Explain the experiments in your own words

For each experiment, try this teaching routine:

1. Explain the problem without reading the code.
2. Draw a tiny graph and act out the algorithm by hand.
3. Point to the variables that remember what you just did.
4. Answer the check question. If you get stuck, revisit that step and explain it again in simpler words.

A **vertex** is a place. An **edge** connects two places. A **weight** is the cost of using a connection. A directed edge is a one-way connection.

## Draw and test your understanding

Use the [flowcharts](flowcharts/README.md) to explain the control flow on paper, then attempt the [36 postgraduate MCQs](mcq/questions.md). The [separate answer key](mcq/answers.md) explains each correct answer and the misleading alternatives.

## Complete worked examples

Use these full walkthroughs after the short explanations below. Each includes the input, algorithm in pseudocode, complete dry run, changing variables, final output, C++ function mapping, and questions to explain aloud.

| Experiment | Walkthrough | What you can trace |
| --- | --- | --- |
| 8 | [BFS and DFS](walkthroughs/08_bfs_dfs.md) | Queue, visited vertices, recursive calls, and every return |
| 9 | [Prim's algorithm](walkthroughs/09_prims.md) | Every selected vertex, key update, parent, and MST cost |
| 10 | [Kruskal's algorithm](walkthroughs/10_kruskals.md) | Sorted edges, group roots, rank updates, cycle rejection, and path compression |
| 11 | [Euler path and circuit detection](walkthroughs/11_euler.md) | Degrees and connectivity for circuit, open-path, and neither cases |
| 12 | [Bellman–Ford](walkthroughs/12_bellman_ford.md) | Relaxation, pass-by-pass distances, predecessors, and reachable negative cycles |
| 13 | [Floyd–Warshall](walkthroughs/13_floyd_warshall.md) | Every intermediate-vertex stage, updated entries, and full matrices |

## Experiment 8: BFS and DFS

**Everyday idea:** You are exploring rooms connected by doors. BFS checks nearby rooms before more distant rooms. DFS follows one route as far as it can, then comes back to try another route.

**What the code remembers:** The adjacency matrix records doors. `visited` records rooms already discovered. The BFS queue is a waiting line: the first room added is the first room processed. DFS uses recursive calls to remember where to return.

**Walk through it:** In the sample, room 0 connects to rooms 1 and 2. BFS puts both in the waiting line. Processing room 1 adds 3 and 4; processing room 2 does not add 4 again. The BFS order is `0 1 2 3 4 5`. DFS always tries smaller-numbered neighbors first, giving `0 1 3 5 4 2`.

**Why it works:** Marking rooms prevents repeated visits, including when doors form a loop. BFS marks a room when adding it to the queue, so it cannot join the waiting line twice. Each traversal needs its own fresh visited list.

**Check yourself:** Why might a vertex be missing from the output? It may be unreachable from the chosen starting vertex. For directed graphs, door direction matters.

**Cost:** With an adjacency matrix, each visited vertex scans a row of V entries. Worst-case time is O(V²), graph storage is O(V²), and traversal storage is O(V).

## Experiment 9: Prim's algorithm

**Everyday idea:** Connect every house to one electricity network as cheaply as possible. Begin with one house. Repeatedly choose the cheapest cable from the connected houses to an unconnected house.

**What the code remembers:** `in_mst` marks connected houses. `key[v]` is the cheapest known cable connecting house v to the network. `parent[v]` records the house at the other end of that cable. A minimum spanning tree (MST) connects all vertices without a cycle and has the smallest possible total edge weight.

**Walk through it:** Start at 0. Add 1 using cost 2, then 2 using cost 3, then 4 using cost 5, then 3 using cost 6. Total cost: `2 + 3 + 5 + 6 = 16`. The printed edges can appear in vertex order rather than selection order.

**Why it works:** The cheapest edge crossing from the current network to the remaining houses is a safe choice for some MST. Adding a new house cannot create a cycle. V houses need V−1 selected cables.

**Check yourself:** Is `key[v]` the full distance from the starting house? No: it is the cost of just one connecting edge. If every remaining key is infinity, the graph is disconnected and no spanning tree exists.

**Cost:** O(V²) time and O(V²) graph storage; O(V) additional arrays.

## Experiment 10: Kruskal's algorithm

**Everyday idea:** Put every possible cable on a price list. Read from cheapest to most expensive. Buy a cable only if it joins two currently separate groups of houses.

**What the code remembers:** Disjoint sets track the groups. `parent` leads to a group's representative. `find` discovers that representative. Path compression makes future searches shorter. `tree_rank` helps keep the parent trees shallow when merging groups; it is not the number of houses in a group.

**Walk through it:** In the [main visual example](walkthroughs/10_kruskals.md), select `0–1 (1)` and `1–2 (2)`, then **reject `0–2 (3)`** because selected path 0–1–2 already exists. Select `1–3 (4)`, then **reject `2–3 (5)`** because selected path 2–1–3 already exists. Finally select `3–4 (6)`. Four accepted edges cost `1 + 2 + 4 + 6 = 13`; rejected edges add nothing. The separate original handout sample still has cost 16.

**Why it works:** A cheap edge joining separate groups is safe to select. An edge within one group is unnecessary because those vertices already have a connecting path. Stop at V−1 edges. Fewer selected edges after considering every edge means the graph is disconnected.

**Check yourself:** When does rank increase? Only when merging two roots of equal rank. Attaching a rank-0 root below a rank-1 root leaves the latter's rank at 1.

**Cost:** Sorting takes O(E log E). With path compression and union by rank, set operations take O(E α(V)) amortized time, where α grows extremely slowly. Initialization takes O(V). Storage is O(V + E).

## Experiment 11: Euler path and circuit detection

**Everyday idea:** Walk every street exactly once. You may pass the same junction repeatedly. A circuit brings you back to your starting junction; an open path ends somewhere else.

**What the code remembers:** `degree[v]` counts streets meeting at a junction. DFS checks that all junctions with streets belong to one connected piece. Isolated vertices have no streets to cover and are ignored.

**Walk through it:** In the four-vertex square, all degrees are 2, so a circuit exists. Remove the closing edge and the two endpoints have degree 1: an open Euler path exists. In a three-spoke star, four vertices have odd degree, so neither exists.

**Why it works:** Entering and leaving an intermediate junction uses streets in pairs. Only the starting and ending junctions can have an unpaired street. Consequently, a connected graph with streets has a circuit with zero odd-degree vertices, an open path with two, and neither with more than two.

**Check yourself:** Are even degrees alone enough? No. Two separate triangles have all-even degrees, but one walk cannot cover both. This program detects existence; it does not construct the actual walk. With no edges, it reports both under the empty-trail convention.

**Cost:** O(V²) time and matrix storage, plus O(V) additional storage.

## Experiment 12: Bellman–Ford

**Everyday idea:** Keep a list of the cheapest known travel costs from home. For every one-way road, ask: “If I reach its beginning and then take this road, is that cheaper than my current route to its end?”

**What the code remembers:** `src`, `dest`, and `weight` hold the directed edges in input order. `distance` holds current best costs. `predecessor` remembers the previous vertex when a route improves. Infinity means no route is known yet.

**Walk through it:** The sample has five vertices and source 0. With immediate updates and the exact edge order in the supplied handout, the arrays are:

| Stage | 0 | 1 | 2 | 3 | 4 |
| --- | --- | --- | --- | --- | --- |
| Initial | 0 | INF | INF | INF | INF |
| Pass 1 | 0 | 6 | 4 | 7 | 2 |
| Pass 2 | 0 | 2 | 4 | 7 | 2 |
| Pass 3 | 0 | 2 | 4 | 7 | -2 |
| Pass 4 | 0 | 2 | 4 | 7 | -2 |

**Why it works:** Without a reachable negative cycle, a shortest route can be chosen without repeated vertices, so it uses at most V−1 edges. V−1 passes are enough, even in an unfavorable edge order. If a reachable edge can still improve a distance afterward, a reachable negative cycle exists. Repeating such a cycle can keep reducing the cost.

**Check yourself:** Why ignore an edge whose starting distance is infinity? We have not found a route to its beginning. A negative cycle in a completely unreachable component must not trigger the source-based warning.

**Cost:** O(VE + V) time including initialization; O(V + E) storage.

## Experiment 13: Floyd–Warshall

**Everyday idea:** Make a travel-price table for every pair of cities. Allow one extra city as a possible stopover at a time. Ask whether travelling through that city is cheaper than the best route already recorded.

**What the code remembers:** `distance_table[i][j]` is the best known cost from i to j. The outer loop chooses stopover k. The inner loops try each starting city i and ending city j.

**Walk through it:** Going from 0 to 2 through 1 costs `5 + 3 = 8`. Going from 0 to 3 through 2 then costs `8 + 1 = 9`, improving the direct cost of 10. Going from 2 to 1 through 3 costs `1 + (-2) = -1`.

**Why it works:** At stage k, a best route either avoids k or is made from a route to k and a route from k. Keeping k as the outer loop preserves this step-by-step rule. Both subroutes must exist before we add their costs.

**Check yourself:** What does a negative diagonal entry mean? A route goes from a city back to itself for a negative cost, revealing a negative cycle. Distances affected by such cycles have no finite minimum, so the program warns rather than presenting the matrix as valid shortest distances.

**Cost:** O(V³) time and O(V²) storage.

## Corrections and conventions from the handouts

- Kruskal's worked parent/rank tables increase a root's rank from 1 to 2 when attaching a rank-0 root. Union by rank keeps it at 1 here. The selected MST and total cost of 16 are unchanged.
- Bellman–Ford's worked table gives vertex 4 a distance of −2 after pass 2. With the listed edge order, edge `1 → 4` is checked before `2 → 1` improves vertex 1 in that pass. Vertex 4 therefore becomes −2 in pass 3. The final distances in the handout are correct.
- The matrix samples spell missing edges as `INF`. Infinity is a missing connection, not a zero-cost edge. The implementation's input convention is documented in the README.
