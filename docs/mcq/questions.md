# Postgraduate MCQs: graph algorithms and implementation reasoning

[Repository guide](../../README.md) · [Flowcharts](../flowcharts/README.md) · [Answers with explanations](answers.md)

**36 questions, one correct answer each.** Suggested time: 90 minutes. Suggested scoring: +1 for a correct answer, 0 otherwise. These are original practice questions, not a claim of alignment with a particular university examination.

Expect reasoning about invariants, counterexamples, traces, correctness, and algorithm modifications. Some questions deliberately extend beyond what the programs implement; these extensions are stated explicitly. Try to justify your choice and reject each alternative before opening the answer key.

**Conventions:** Vertices are numbered from 0. An MST graph is connected, weighted, undirected, and simple unless stated otherwise. Euler graphs are undirected and simple unless stated otherwise. Shortest-path graphs are directed. Arithmetic is exact and INF is mathematical infinity unless a question explicitly discusses finite sentinels. Complexity questions treat V and E as variable input sizes, abstracting away the lab programs' fixed array limits. A reachable vertex has a path from the selected source. “Path” in the Euler questions means an edge-once trail, as in the repository.

## Experiment 8: BFS and DFS

### Q01. Directed BFS invariant — analysis

BFS runs from s in a directed, unweighted graph. Let d[x] be the minimum number of edges from s to reachable vertex x. For any directed edge u → v with u reachable, which statement is always true?

- A. d[v] = d[u] + 1.
- B. d[v] ≤ d[u] + 1, but d[v] can be much smaller than d[u].
- C. |d[v] − d[u]| ≤ 1.
- D. d[v] ≥ d[u].

### Q02. Changing the marking rule — implementation analysis

A modified BFS marks a vertex only when dequeuing it. On dequeue, it skips processing if the vertex was already marked. It still enqueues a neighbor whenever that neighbor is currently unmarked. On directed simple graphs with E ≥ 1, what is the tight worst-case order of the maximum number of pending queue entries over a run, allowing repeated entries for the same vertex?

- A. Θ(1), because already-visited vertices are skipped.
- B. Θ(V), because each distinct vertex is expanded at most once.
- C. Θ(E), because many parents can enqueue the same still-unmarked vertices.
- D. Θ(VE), because every edge can enqueue a vertex V times.

### Q03. Representation and sparse graphs — complexity

Consider a family of connected simple undirected graphs with E = Θ(V). Ignoring the input-reading step, compare the repository's matrix BFS with an otherwise equivalent adjacency-list BFS that marks on enqueue. What are their worst-case traversal times?

- A. Matrix: Θ(V²); adjacency list: Θ(V).
- B. Matrix: Θ(V); adjacency list: Θ(V log V).
- C. Both: Θ(V²), because BFS visits every vertex.
- D. Both: Θ(E log V), because a queue must be maintained.

### Q04. Detecting a directed cycle with DFS — correctness

An engineer modifies DFS to report a directed cycle whenever it sees an edge to any vertex whose `visited` flag is true. Which correction is necessary for this rule to be sound?

- A. Ignore only the edge to the DFS parent, as in a simple undirected graph.
- B. Report a cycle only if the neighbor has a larger numerical identifier.
- C. Mark a vertex only after all recursive calls return, with no other state.
- D. Distinguish vertices active on the recursion stack from completed vertices; an edge to an active vertex proves a cycle.

### Q05. Graph diameter versus recursion depth — analysis

Run the repository's recursive DFS on the complete undirected graph K_V, with V ≥ 2, starting at 0 and scanning neighbors in increasing order. What is the maximum number of simultaneously active DFS calls, and why?

- A. V: DFS can keep choosing the next unvisited vertex before returning.
- B. 2: the graph's diameter is 1.
- C. Θ(log V): each call halves the set of unvisited vertices.
- D. E: one recursive call stays active for each edge.

### Q06. Tie-breaking in BFS — invariance

Two BFS executions use the same graph and source but different neighbor orders. Both mark on enqueue. Which result must be identical, and which may differ?

- A. The full traversal order is identical, but distance labels may differ.
- B. The reachable set and shortest edge-count distances are identical, but traversal order and BFS-tree parents may differ.
- C. The parents are identical, but the reachable set may differ.
- D. All outputs, including parents, must differ whenever neighbor order differs.

## Experiment 9: Prim's algorithm

### Q07. The strength of the cut property — proof reasoning

For a connected weighted undirected graph, let e be the **unique** minimum-weight edge crossing some nontrivial cut. What must be true?

- A. e belongs to an MST only if its weight is nonnegative.
- B. e can be excluded from every MST if it is not globally cheapest.
- C. e belongs to at least one MST, but uniqueness on the cut tells us nothing more.
- D. e belongs to every MST, because replacing another crossing edge with e would strictly reduce the cost of any spanning tree that omits it.

### Q08. Transforming all weights — analysis

Add the same real constant c to every edge weight of a connected V-vertex graph, with no overflow or representation changes. Which statement is correct?

- A. Negative c may create negative cycles, invalidating the MST problem.
- B. The set of MSTs is unchanged, and every spanning tree's total changes by (V−1)c.
- C. Only Prim's starting vertex determines whether the old MST remains optimal.
- D. The MST total changes by Ec, so graphs with many unused edges are affected most.

### Q09. MST versus shortest-path tree — counterexample

A triangle has edges 0–1 of weight 2, 0–2 of weight 3, and 1–2 of weight 2. Prim starts at 0. Which conclusion is correct?

- A. Prim selects 0–1 and 0–2, because both are direct routes from the start.
- B. Prim's result must minimize each vertex's source distance because it minimizes total edge weight.
- C. Prim selects 0–1 and 1–2, totaling 4, but its tree route from 0 to 2 costs 4 while the graph's shortest route costs 3.
- D. Prim is undefined because two edges share a weight.

### Q10. Failure to find a finite key — invariant reasoning

On a disconnected graph, the matrix implementation has added all vertices reachable from its starting vertex. Some vertices remain outside the tree. Why does `find_min_key()` return −1 at the next iteration?

- A. No edge joins the current component to any remaining vertex, so every eligible key remains INF and none satisfies `key[v] < smallest`.
- B. The sum of selected edge weights necessarily overflows.
- C. Some remaining vertex must have negative degree.
- D. The starting vertex's key becomes INF after it is selected.

### Q11. Exact tie behavior — dry run

An undirected four-cycle has edges 0–1, 1–2, 2–3, and 3–0, all of weight 1. Run the repository's Prim implementation from 0. It scans vertex indices upward and replaces a key only for a strictly cheaper edge. What is the final `parent` array in order 0,1,2,3?

- A. `[-1,0,3,0]`
- B. `[-1,0,1,2]`
- C. `[-1,2,3,0]`
- D. `[-1,0,1,0]`

### Q12. Unique MSTs — evaluating a claim

Which statement about edge weights and uniqueness is correct for a connected weighted undirected graph?

- A. Any repeated edge weight implies multiple MSTs.
- B. All edge weights must be distinct for the MST to be unique.
- C. Distinct edge weights guarantee uniqueness, but distinctness is not necessary; a triangle with weights 1, 1, and 3 has a unique MST.
- D. Every connected graph has a unique MST regardless of weights.

## Experiment 10: Kruskal and disjoint sets

### Q13. Union by rank plus path compression — dry run

Initialize four singleton sets. Using the repository's `unite` tie rule, perform `unite(0,1)`, `unite(2,3)`, `unite(0,2)`, and then `find(3)`. On equal ranks, the second root becomes a child of the first. What are the final parent and rank arrays?

- A. parent `[0,0,0,2]`; rank `[2,0,1,0]`
- B. parent `[0,0,0,0]`; rank `[2,0,1,0]`
- C. parent `[0,0,0,0]`; rank `[1,0,0,0]`
- D. parent `[0,0,2,2]`; rank `[1,0,1,0]`

### Q14. What disjoint-set parents represent — invariant

During Kruskal, `parent[2]` may become 0 even though no original edge 0–2 exists. Which explanation is correct?

- A. Parent pointers encode set representatives; selected graph edges are stored separately. Equal representatives mean an existing selected-edge path connects the vertices.
- B. Kruskal has silently inserted a free edge 0–2 into the graph.
- C. Path compression is valid only when every vertex pair has an edge.
- D. The MST must be reconstructed by interpreting every disjoint-set parent pointer as a selected graph edge.

### Q15. The cycle property — proof reasoning

An edge e is the **unique heaviest** edge on a cycle in a connected weighted undirected graph. Which conclusion follows?

- A. Every MST contains e because the graph is connected.
- B. e can be excluded only if its endpoints already have the same rank.
- C. The whole cycle must be excluded from every MST.
- D. No MST contains e; if a spanning tree contains it, removing it creates a cut crossed by a cheaper edge from that cycle.

### Q16. Counting rejected edges — analysis

Modify Kruskal to continue scanning **all E edges**, even after selecting V−1 edges. The input is a connected simple undirected graph. With the normal cycle test, how many edges are rejected in total?

- A. E−V
- B. V−1
- C. E−V+1
- D. The count depends on edge weights even when V and E are fixed.

### Q17. Interpreting the disjoint-set complexity bound — complexity

For a sequence of m operations, including the initial makesets, on V elements, with m ≥ V, which statement accurately describes union by rank combined with path compression?

- A. The sequence has an O(m α(V)) amortized upper bound; this does not assert that each individual `find` takes worst-case O(1) time.
- B. Every individual `find` is worst-case O(1) after the first union.
- C. Rank must be recomputed from the actual tree height after every path compression to obtain the bound.
- D. Sorting Kruskal's edges is included in the O(m α(V)) bound automatically.

### Q18. Stable ordering of equal-weight edges — evaluation

Two input files represent the same connected weighted graph but list equal-weight edges in different orders. The repository uses `stable_sort` by weight. Which statement is correct?

- A. Stability forces both runs to select exactly the same MST edges.
- B. Different MST edge sets may be selected, but their minimum total weight is the same.
- C. At least one run must fail the cycle check incorrectly.
- D. Different ordering changes a fixed graph's minimum possible spanning-tree cost.

## Experiment 11: Euler paths and circuits

### Q19. Removing a non-bridge — structural reasoning

A connected simple undirected graph has all degrees even. Remove one edge e, assuming it is not a bridge, so the graph remains connected. What can be concluded about the remaining graph?

- A. It still has an Euler circuit because connectivity is preserved.
- B. It has neither an Euler path nor an Euler circuit because one edge is missing.
- C. Its number of odd-degree vertices is unchanged.
- D. It has an open Euler path but no circuit, because the two endpoints of e become odd.

### Q20. Joining two circuits — construction

Take two vertex-disjoint triangles. Add one edge between one vertex of the first triangle and one vertex of the second. What Euler structure does the resulting graph have?

- A. An Euler circuit, because every original triangle had one.
- B. Neither, because an Euler path can never contain a bridge.
- C. An open Euler path, with endpoints at the two vertices incident to the added edge.
- D. Two odd vertices, but the graph is still disconnected.

### Q21. Repairing parity with added edges — optimization

A connected undirected graph has exactly four odd-degree vertices. You may add edges between any distinct existing vertices, allowing parallel edges in the augmented graph. Every added edge counts as one, regardless of length or weight. What is the minimum number of added edges needed to make all degrees even?

- A. 1
- B. 2
- C. 3
- D. 4

### Q22. Connectivity versus isolated vertices — implementation reasoning

An input contains two disconnected triangles and three isolated vertices. All non-isolated vertices have degree 2. What does the repository's Euler detector report, and why?

- A. Neither exists, because the two edge-containing components are disconnected; isolated vertices are irrelevant.
- B. Both exist, because all degrees, including the isolated degrees, are even.
- C. Path only, because there are two nontrivial components.
- D. Invalid input, because isolated vertices are forbidden.

### Q23. Extending the matrix to multigraphs — representation design

Suppose the Euler detector is extended to allow parallel edges and self-loops. Which representation change makes row-sum degree calculation correct?

- A. Keep a 0/1 matrix and set each self-loop's diagonal entry to 1.
- B. Count parallel edges off the diagonal, but keep each diagonal loop count unchanged because loops contribute degree 1.
- C. Store edge multiplicities off the diagonal and twice the self-loop count on the diagonal; connectivity should test for positive entries rather than equality to 1.
- D. Keep the original matrix and count the number of nonzero entries in each row.

### Q24. Why the undirected test cannot be reused unchanged — counterexample

A directed graph has edges 0 → 1, 0 → 2, and 1 → 2. Its underlying undirected graph is a triangle with all degrees even. Which conclusion is correct for a directed walk using each directed edge exactly once?

- A. A directed Euler circuit exists because the underlying undirected graph has one.
- B. An open directed Euler path exists from 0 to 2 because these are the only imbalanced vertices.
- C. An open directed Euler path exists from 1 to 0 because reversing traversal is always allowed.
- D. Neither exists: outdegree minus indegree is 2 at vertex 0 and −2 at vertex 2, exceeding the allowed endpoint imbalances of +1 and −1.

## Experiment 12: Bellman–Ford

### Q25. Input order and propagation — worst-case trace

Let V ≥ 3. A directed path is 0 → 1 → 2 → … → V−1, with every edge weight 1 and source 0. Enter its edges in reverse order, starting with (V−2) → (V−1) and ending with 0 → 1. With immediate in-place updates and complete scans in that order, after which pass does V−1 first receive its final finite distance?

- A. Pass 1.
- B. Pass V−1.
- C. Pass V.
- D. Pass ⌈log₂ V⌉.

### Q26. Immediate updates do not reorder edges — dry run

Use the repository's five-vertex Bellman–Ford sample, source 0, and the following input order: `(0,1,6), (0,3,7), (1,2,5), (1,3,8), (1,4,-4), (2,1,-2), (3,2,-3), (3,4,9), (4,0,2), (4,2,7)`. What is `distance` immediately after the second full pass?

- A. `[0,6,4,7,2]`
- B. `[0,2,4,7,-2]`
- C. `[0,2,4,7,2]`
- D. `[0,2,7,7,-2]`

### Q27. Safe early termination — correctness

Consider adding an optimization that stops after a full pass in which no edge changes any distance, while retaining the reachability guard. Which claim is valid under exact arithmetic?

- A. The distances are already final for this source, and no negative cycle is reachable from it; unreachable negative cycles may still exist.
- B. Early termination is safe only if all edge weights are nonnegative.
- C. One unchanged edge is sufficient to stop the entire algorithm.
- D. The entire graph is guaranteed to contain no negative cycle, including unreachable components.

### Q28. Which distances are unbounded below? — analysis

A negative-weight cycle C is reachable from source s. For a vertex t, which condition is sufficient to conclude that the cost of s-to-t walks is unbounded below?

- A. t can reach s.
- B. t is reachable from s, even if no route from any negative cycle leads to t.
- C. t has a negative-weight incoming edge.
- D. Some vertex on C can reach t.

### Q29. Detecting negative cycles anywhere — algorithm adaptation

Instead of selecting one source, initialize every vertex's distance to 0, perform the normal V−1 relaxation passes, and then scan for an additional improvement. What does this modification accomplish?

- A. It correctly computes shortest distances from every source simultaneously.
- B. It makes all negative edges disappear from consideration.
- C. It detects a negative cycle in any component, as if a new zero-edge super-source reached every vertex; the resulting distances are not distances from the original selected source.
- D. It can detect only cycles containing vertex 0.

### Q30. Replacing strict improvement by equality — debugging

For the relaxation passes only, change `<` to `<=` and update the predecessor even on equal cost. Keep the final negative-cycle check strictly `<`. On edges 0 → 1 and 1 → 0, both of weight 0, in that input order, with source 0, what issue can occur?

- A. Distances remain correct, but predecessors can form the cycle 0 ← 1 ← 0, breaking naive path reconstruction.
- B. The distance to 0 becomes negative.
- C. The strict final check must report a negative cycle.
- D. Equality updates cannot change any predecessor.

## Experiment 13: Floyd–Warshall

### Q31. The dynamic-programming invariant — proof reasoning

Assume no negative cycle. After completing outer-loop stage k in the standard Floyd–Warshall algorithm, what does `distance_table[i][j]` represent?

- A. The cheapest i-to-j route with at most k edges.
- B. The cheapest i-to-j route whose endpoints are both at most k.
- C. The cheapest i-to-j route whose intermediate vertices are drawn from {0,…,k}, with arbitrary endpoints i,j.
- D. The cheapest i-to-j route that must use k exactly once.

### Q32. A loop-order counterexample — dry run

A four-vertex graph has only edges 0 → 3, 3 → 2, and 2 → 1, all of weight 1. Initialize the usual distance matrix. An incorrect variant performs just one sweep with loop order **i, then j, then k**, all increasing from 0 to 3, using in-place updates. What is its final entry for 0 → 1?

- A. INF: it processes destination 1 before discovering the route from 0 to 2, and never revisits that entry.
- B. 3: any permutation of the three loops works in one sweep.
- C. 2: one intermediate vertex is omitted from the cost.
- D. −1: reversing the loop order reverses an edge weight.

### Q33. Affected pairs in the presence of a negative cycle — analysis

As a mathematical extension beyond this program's early-exit behavior, suppose a negative cycle passes through vertex c. Which condition characterizes the ordered pairs (i,j) whose walk costs are unbounded below **by repeating this cycle**?

- A. i and j are both in the same weakly connected component as c.
- B. i can reach j, with no other reachability condition.
- C. j can reach c and c can reach i.
- D. i can reach c and c can reach j.

### Q34. Finite INF and negative weights — implementation hazard

A faulty implementation stores missing distances as a large finite positive number M and removes the finite-subpath guards. Suppose `distance_table[i][k] = M`, `distance_table[k][j] = -5`, and `distance_table[i][j] = M`, with no overflow. What happens?

- A. No update occurs because M is automatically treated as mathematical infinity.
- B. Integer arithmetic throws an exception on M−5.
- C. It installs the spurious finite value M−5, inventing a route from i through unreachable k.
- D. It correctly finds a negative cycle through i.

### Q35. Identify the stage — dry run

Start with the repository's matrix `[[0,5,INF,10], [INF,0,3,INF], [INF,INF,0,1], [INF,-2,INF,0]]`. Immediately after completing stage k=2, what are entries 0 → 3 and 2 → 1?

- A. 10 and −1.
- B. 9 and INF.
- C. 9 and −1.
- D. 8 and INF.

### Q36. Reusing the recurrence for reachability — algorithm design

Replace the numeric matrix by booleans R. Initialize R[i][j] true for each directed edge and initialize every diagonal true. Run the k,i,j loops with `R[i][j] = R[i][j] OR (R[i][k] AND R[k][j])`. What is computed?

- A. Reflexive transitive closure: whether a path of zero or more edges exists between every ordered pair.
- B. A minimum spanning tree encoded as booleans.
- C. The parity of the number of distinct paths between each pair.
- D. Only reachability by exactly two edges.

## Review after attempting

Open the [answer key and reasoning](answers.md). For each missed question, identify the assumption you overlooked, draw a small counterexample, and explain the correct rule without algorithm jargon. Then revisit that algorithm's [flowchart](../flowcharts/README.md) and [worked example](../explain_it_simply.md#complete-worked-examples).
