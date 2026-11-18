# MCQ answer key and explanations

[Question paper](questions.md) · [Flowcharts](../flowcharts/README.md) · [Worked examples](../explain_it_simply.md#complete-worked-examples)

Each question has one correct option. Explanations state the rule and identify why the alternatives fail. These answers use the assumptions stated in the question paper; in particular, complexity abstracts away fixed classroom array capacities.

## Quick answer key

| Topic | Answers |
| --- | --- |
| BFS / DFS | Q01 B · Q02 C · Q03 A · Q04 D · Q05 A · Q06 B |
| Prim | Q07 D · Q08 B · Q09 C · Q10 A · Q11 D · Q12 C |
| Kruskal | Q13 B · Q14 A · Q15 D · Q16 C · Q17 A · Q18 B |
| Euler | Q19 D · Q20 C · Q21 B · Q22 A · Q23 C · Q24 D |
| Bellman–Ford | Q25 B · Q26 C · Q27 A · Q28 D · Q29 C · Q30 A |
| Floyd–Warshall | Q31 C · Q32 A · Q33 D · Q34 C · Q35 B · Q36 A |

## BFS and DFS

### Q01 — B

A shortest route to u followed by u → v is a candidate route to v of length d[u]+1, giving the upper bound. There is no corresponding lower bound for a directed edge: a long path can end with an edge back to the source, whose distance is 0. Thus A and D are too strong. C is an undirected-edge property; its reverse bound relies on being able to traverse the edge both ways.

**Explain it simply:** “This road offers one route to v, but v may already have a much shorter route.”

### Q02 — C

Every vertex is expanded at most once because repeated dequeues are skipped. Each expanded vertex scans each of its outgoing edges once, so at most E edge-triggered entries plus the initial source can be enqueued. Hence the queue is O(E) for E≥1.

For a tight example, connect source s to n vertices A, and connect every A vertex to all n vertices B, using directed edges. All A vertices are already ahead of B in the queue. Before any B is dequeued and marked, the A vertices enqueue n² entries for B. Here V=2n+1 and E=n+n², so pending queue size is Θ(E), exceeding Θ(V). A and B confuse distinct expanded vertices with pending entries; D counts edge scans that do not occur.

### Q03 — A

Because the graph is connected, all V vertices are expanded. Matrix BFS inspects V matrix entries per vertex, giving Θ(V²). A list implementation scans each vertex and adjacency entry, Θ(V+E)=Θ(V) on this sparse family. The queue requires constant time per enqueue/dequeue; it contributes no logarithmic factor. Visiting V vertices does not force V² work when neighbors are stored as lists.

### Q04 — D

An active vertex is an ancestor on the current recursive call chain. A directed edge back to it closes a directed cycle. A completed visited vertex may instead be reached by a forward or cross edge in a DAG. For example, edges 0→1, 0→2, 1→2 are acyclic, yet DFS eventually sees the already-completed vertex 2 from 0.

A applies to the parent-edge issue in undirected DFS and misses directed two-cycles. Vertex numbering in B has no cycle meaning. C fails to mark active calls, allowing endless recursion on a cycle.

### Q05 — A

The calls follow 0,1,2,…,V−1 before any returns, since every next unvisited vertex is adjacent. There are V active calls at the deepest point. A graph's diameter measures shortest routes, not the depth of the route DFS happens to choose. DFS does not halve the input, and a new call is made only for an unvisited vertex, not for each edge.

### Q06 — B

Reachability and minimum edge counts are properties of the graph and source. BFS preserves them regardless of neighbor order. When two vertices in the same layer can discover a vertex in the next layer, their processing order can determine its parent. For example, 0→1, 0→2, 1→3, 2→3 permits parent[3] to be either 1 or 2. A and C change graph-invariant results; D claims a difference is mandatory, which it is not.

## Prim's algorithm

### Q07 — D

Take a hypothetical MST T omitting e. Adding e creates a cycle containing some other edge f crossing the same cut. Because e is the unique cheapest crossing edge, w(e)<w(f). Replacing f with e gives a strictly cheaper spanning tree, contradicting optimality. Negative weights do not affect the exchange argument, and e need not be globally cheapest. C would be the weaker guarantee for an arbitrary tied minimum crossing edge, but uniqueness gives membership in every MST.

### Q08 — B

Every spanning tree has exactly V−1 edges, so all candidate tree costs shift by the same amount (V−1)c. Their relative ordering and ties are unchanged. Cycles do not invalidate the MST problem because the candidates are trees. The start vertex is irrelevant to this mathematical transformation, and E counts edges not selected by a particular tree.

Contrast with shortest paths: different routes can use different numbers of edges, so adding a constant to all edge weights need not preserve shortest routes.

### Q09 — C

Prim first selects 0–1 of weight 2. From vertex 1, it replaces vertex 2's key of 3 by the cheaper edge 1–2 of weight 2. The MST total is 4. However, its route from 0 to 2 costs 2+2=4, whereas the direct graph edge costs 3. The objective is total selected-edge cost, not separate source distances. Equal weights are allowed, so D is false.

### Q10 — A

Keys become finite only through edges from already-selected vertices. Once the entire reachable component is selected, no such edge leads outside it. All remaining keys stay INF. Since `smallest` begins at INF and the comparison is strict, no candidate is chosen and `best` stays −1. There is no required overflow, degrees are not negative, and the source's key is never reset to INF.

### Q11 — D

Selecting 0 sets keys of 1 and 3 to 1, both with parent 0. The upward scan chooses vertex 1 before 3. Vertex 1 sets key[2]=1 and parent[2]=1. The next upward scan chooses 2 before 3, but edge 2–3 has equal weight, so strict improvement leaves parent[3]=0. The result is `[-1,0,1,0]`. A and C would require different selection or parent updates; B would require replacing an equal-cost parent.

### Q12 — C

Distinct weights are sufficient for uniqueness by the cut/exchange argument, but not necessary. In the stated triangle, selecting both weight-1 edges gives the only tree of total 2. Any alternative must use the weight-3 edge, totaling 4. Thus A and B mistake a sufficient condition for a necessary one. D is disproved by a triangle whose three edges all have weight 1.

## Kruskal and disjoint sets

### Q13 — B

After the first two unions, parent is `[0,0,2,2]` and rank is `[1,0,1,0]`. The third union merges equal-rank roots 0 and 2, giving parent `[0,0,0,2]` and rank `[2,0,1,0]`. `find(3)` follows 3→2→0, then sets parent[3]=0. Rank is not lowered during path compression; the stored rank at former root 2 is not cleared. A omits compression, C incorrectly recomputes rank, and D omits the third union.

### Q14 — A

Disjoint sets track connectivity of the selected-edge forest. Their parent pointers are an internal representation that can change during compression, while the selected MST edges do not change. Kruskal stores those original edges separately in `selected`. No free edges are created, no complete-graph assumption is needed, and treating set-parent pointers as graph edges could invent nonexistent connections.

### Q15 — D

If a spanning tree contains e, remove e to split it into two components. The rest of the original cycle provides a path between e's endpoints, so at least one other cycle edge crosses this new cut. That edge is strictly lighter than e. Replacing e produces a cheaper tree. The whole cycle cannot be included in a tree, but its other edges need not all be excluded. Disjoint-set ranks have no role in this weight argument.

### Q16 — C

A connected graph yields exactly V−1 accepted edges. If all E edges are scanned, the other E−(V−1)=E−V+1 are rejected. Weights can change which edges are accepted, not this count. The original program stops early, so its number of examined/rejected edges need not equal this formula; the question explicitly changes that stopping rule.

### Q17 — A

Amortized analysis bounds the total work across a sequence. Compression makes later finds cheap, but a particular find can still traverse several parent links. Rank need not track current exact height after compression. Sorting is a separate Kruskal step with its own cost, usually O(E log E), and is not a disjoint-set operation.

### Q18 — B

Stable sorting retains the supplied order within a weight tie; it does not impose a canonical graph-wide ordering. A triangle with all weights 1 can produce any of its three spanning trees depending on the order, each costing 2. Cycle detection still works because it tests connectivity, independent of tie order. Input order cannot change the graph's optimum cost.

## Euler paths and circuits

### Q19 — D

Removing a non-loop edge subtracts one from each endpoint's degree. Both previously even degrees become odd; all other degrees remain even. Connectivity is preserved by the stated non-bridge assumption. Exactly two odd vertices give an open Euler path, with those endpoints, and exclude an Euler circuit. Connectivity alone does not preserve even degrees.

### Q20 — C

Each triangle starts with all degrees 2. The new connecting edge raises the two incident degrees to 3 and joins the components. Thus exactly two vertices are odd. Start at one, traverse its triangle and return to it, cross the bridge, traverse the other triangle, and finish at the other odd vertex. A bridge can appear in an open Euler path, though not in a nonempty connected all-even graph.

### Q21 — B

One added edge changes parity at exactly two distinct endpoints, so it cannot repair four odd vertices. Pair the four odd vertices into two pairs and add one edge for each pair. All four degrees become even, and adding edges cannot destroy connectivity. This achieves the lower bound of two. The permission to add parallel edges prevents existing adjacency from blocking the construction. With other restrictions or length costs, this would be a different optimization problem.

### Q22 — A

The DFS starts in one triangle and cannot reach the other. Vertices in that second triangle have positive degree but remain unvisited, so `connected()` returns false. Isolated vertices neither cause nor fix this failure. An even-degree test alone is insufficient, the component count does not substitute for the odd-vertex count, and isolated vertices are valid input.

### Q23 — C

Each parallel edge contributes one to the degree of each endpoint, so off-diagonal cells must store multiplicity. Each loop contributes two incidences to its own vertex, so doubling its count on the diagonal makes a row sum equal the degree. An adjacency entry of 2 or greater must still count as an available connection during DFS; testing `> 0` handles it. A and D lose multiplicities, while B undercounts loops. This describes an extension; the current code deliberately rejects loops and repeated edges.

### Q24 — D

The outdegree-minus-indegree values are `[2,0,-2]`. A directed open Euler trail requires +1 at its start, −1 at its end, and 0 elsewhere; a circuit requires all zero. This graph fails both conditions. Merely counting the number of imbalanced vertices, as B does, is insufficient; the magnitude matters. Ignoring direction or reversing an edge does not produce a valid directed trail.

## Bellman–Ford

### Q25 — B

At the start of pass 1, only 0 is reachable, and 0→1 is processed last. Pass 1 therefore reaches only vertex 1. At pass 2, 1→2 becomes useful, but its outgoing successor edge was already checked earlier in that pass. By induction, pass p first reaches vertex p. Vertex V−1 first becomes finite in pass V−1. Forward edge order could propagate the whole path in one pass; reverse order demonstrates why the general guarantee needs V−1.

### Q26 — C

Pass 1 ends at `[0,6,4,7,2]`. In pass 2, edge 1→4 is examined while distance[1] is still 6, so its candidate remains 2. Later, 2→1 improves distance[1] to 4−2=2. The algorithm does not jump backward to reprocess 1→4, so distance[4] stays 2 until pass 3. A misses the improvement to 1, B applies it to an earlier edge retroactively, and D also discards the already-better distance to 2.

### Q27 — A

A full unchanged pass means all reachable edges already satisfy `d[v] ≤ d[u]+w(u,v)`. Since distances began at INF except at the source and each finite value arose from an actual walk, they are valid route upper bounds. The satisfied inequalities prevent any route from improving them. A reachable negative cycle would make these inequalities inconsistent: summing them around the cycle would imply 0≤a negative total. Negative edges alone do not prevent convergence. One unchanged edge proves nothing about other edges, and an unreachable cycle is never relaxed.

### Q28 — D

Take a route s→C, repeat C arbitrarily many times, then follow C→t. Each repetition lowers the cost by the cycle's negative total. Reachability of t from s alone does not ensure the cycle can feed a route to t. A path t→s goes in the wrong direction, and one negative incoming edge does not by itself allow unlimited repetition.

### Q29 — C

Initializing all original vertices to zero is equivalent to first relaxing zero-weight edges from a hypothetical super-source to every vertex. All components are therefore reachable for cycle detection. Without a negative cycle, a shortest relevant simple path among the V original vertices needs at most V−1 original edges; the normal passes and extra scan suffice. This computes one set of super-source-relative potentials, not the V separate rows of all-pairs distances. Negative edges remain important, and detection is not restricted to vertex 0.

### Q30 — A

For V=2 there is one pass. Edge 0→1 sets distance[1]=0 and predecessor[1]=0. Edge 1→0 ties distance[0]=0, and the modified equality rule sets predecessor[0]=1. Thus both distances are zero but following predecessor pointers loops forever. The final strict comparison finds no improvement, correctly reporting no negative cycle. Equality changes pointers without making any distance negative.

## Floyd–Warshall

### Q31 — C

The stage index controls which vertices may occur internally in a route. It does not count edges or restrict the endpoints. At stage k, a best route either avoids k, retaining its previous cost, or can use k by combining the best previously permitted i→k and k→j routes. D wrongly requires using k even when avoiding it is cheaper. This invariant is why the k loop is outermost.

### Q32 — A

While processing i=0,j=1, both distance[0][2] and distance[3][1] are still INF, so no k supplies a complete route. Later in the same row, j=2 discovers 0→3→2 of cost 2. But j=1 has already passed and is never revisited for i=0. Other rows cannot directly change row 0 in this loop order. The final value stays INF even though the true shortest cost is 3. This counterexample disproves the claim that arbitrary loop order is safe for a single sweep.

### Q33 — D

You must be able to enter the cycle from i and leave it toward j. Then repeating the cycle reduces the i-to-j walk cost without limit. Weak connectivity ignores direction and is insufficient. A direct or indirect i→j route need not touch or be reachable from the cycle. C reverses both required directions. The repository stops at the first detected negative cycle and does not implement this per-pair classification.

### Q34 — C

Ordinary finite arithmetic gives M−5<M, satisfying the faulty improvement test. It creates a finite-looking result even though i cannot reach k. No overflow or exception is required. Mathematical infinity would obey INF+(−5)=INF, but an integer sentinel does not. The reachability guards encode that distinction; this spurious update alone does not establish a negative cycle.

### Q35 — B

At k=1, 0→2 becomes 5+3=8. At k=2, 0→3 becomes 8+1=9. The improvement 2→1 requires the stopover 3, using 2→3→1 with cost 1−2=−1, so it appears only at k=3. A retains an obsolete cost and advances the later update too early; C advances that update too early; D confuses the cost to vertex 2 with the cost to vertex 3.

### Q36 — A

Boolean OR chooses between already-known reachability and a newly available route. AND requires both subroutes i→k and k→j. The same intermediate-vertex induction yields transitive closure; the true initial diagonal includes zero-edge paths, making it reflexive. Boolean operations neither minimize tree weights nor count paths or their parity. Iterating over all k incorporates paths with many edges, not just two.

## Turn the answer key into an oral explanation

For a wrong answer, write the relevant invariant in one sentence, draw the smallest graph that exposes the mistake, and trace it through the matching flowchart. For a correct answer, explain why the closest distractor is wrong; recognizing the option is weaker evidence of understanding than constructing the counterexample.
