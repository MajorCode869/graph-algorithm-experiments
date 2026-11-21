# Experiment 12: Bellman–Ford shortest paths

[C++ program](../../src/experiment_12_bellman_ford.cpp) · [All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [Flowchart](../flowcharts/README.md#bellman-ford) · [MCQs](../mcq/questions.md)

## 1. What are we finding?

**Starting at one chosen vertex, find the minimum total cost of reaching each vertex.** This starting vertex is called the **source**.

An edge's **weight** is its cost. Add the weights along a route to get its total cost. “Shortest” means cheapest total weight, not necessarily the fewest edges.

For example, suppose these directed edges exist:

```text
0 → 1 costs 8
0 → 2 costs 5
2 → 1 costs -2
```

The direct route to 1 costs 8. Going **0 → 2 → 1 costs 5−2 = 3**, so it is cheaper. A negative weight acts like a credit; Bellman–Ford can handle it. An arrow is one-way: edge 2 → 1 does not automatically provide edge 1 → 2.

The program prints each vertex's **distance** and **predecessor**—the previous vertex on its chosen cheapest route. It does not print the full routes.

## 2. The idea: keep improving the prices

### What does “relax an edge” mean?

For an edge u → v, ask:

> “Can I reach u, then take this edge, for less than my current price for v?”

```text
candidate cost = distance[u] + edge weight
```

In the example above, suppose `distance[1] = 8` and `distance[2] = 5`. For edge 2 → 1 of weight −2:

```text
candidate = 5 + (-2) = 3
3 < 8, so replace distance[1] with 3
Set predecessor[1] = 2: the improved route reaches 1 from 2
```

Checking an edge this way is called **relaxation**. If the candidate is equal or worse, keep the existing values. Distances are our best known prices so far; an update does not mean that vertex is finished forever.

### What is a negative cycle?

A **cycle** follows directed edges and returns to its starting vertex. It is negative when its edge weights add to a negative number.

```text
1 → 2 costs -2
2 → 1 costs -2
One trip around the cycle costs -4.
```

Repeating it keeps reducing the route cost: there is no lowest cost for vertices reachable after that cycle. This matters only if the source can reach the cycle.

A negative edge alone is fine; it need not form a negative cycle.

### Why do we need several passes?

A **pass** examines every input edge once, in input order. A useful edge may appear before the edge that makes its starting vertex reachable.

**Worst case: the edges are listed backward along the route.** Take five vertices, source 0, and cost 1 on every edge:

```text
0 → 1 → 2 → 3 → 4
```

Complete input (the final 0 is the source):

```text
5 4
3 4 1
2 3 1
1 2 1
0 1 1
0
```

Every pass checks **3→4, 2→3, 1→2, 0→1**, in that order.

| Stage | Only successful update | Distances `[0,1,2,3,4]` |
| --- | --- | --- |
| Initially | None; INF means no known route. | `[0,INF,INF,INF,INF]` |
| Pass 1 | 0→1 gives distance[1]=1. | `[0,1,INF,INF,INF]` |
| Pass 2 | 1→2 gives distance[2]=2. | `[0,1,2,INF,INF]` |
| Pass 3 | 2→3 gives distance[3]=3. | `[0,1,2,3,INF]` |
| Pass 4 | 3→4 gives distance[4]=4. | `[0,1,2,3,4]` |

**Why must the improvement wait?** In pass 1, by the time 0→1 makes vertex 1 reachable, the program has already checked 1→2. It does not go backward through the list, so 1→2 gets another chance in pass 2. The same delay repeats along the chain. All **4 = V−1 passes** are necessary to reach vertex 4.

**Checking an edge is not the same as updating a distance:**

- A **check** asks whether the edge's start is reachable and its candidate cost is cheaper. Every edge gets checked in every pass.
- An **update** happens only when both conditions hold. An unreachable start or an equal/worse cost leaves the distance and predecessor unchanged.

Here, four passes × four edges = **16 checks but only 4 successful updates**. Each edge succeeds once, although it is checked four times. These counts exclude the extra negative-cycle scan, which adds four checks and no updates.

**Why V−1 passes (V = number of vertices)?** Without a reachable negative cycle, a cheapest route can be chosen without repeated vertices. With V vertices, that route has at most V−1 edges. Each full pass guarantees enough progress for one more edge of such a route, so V−1 passes suffice.

Updates happen immediately: later edges in the same pass can use them. A favorable edge order may spread improvements faster. This program still performs all V−1 passes.

### Why one extra check?

After V−1 passes, the program checks every edge once more. **If a reachable edge can still improve a distance, a reachable negative cycle exists.** It prints a warning instead of the distance table.

## 3. Data structures: what the code remembers

| Variable | Type and starting value | Meaning |
| --- | --- | --- |
| `vertices`, `edges`, `source` | `int`, read from input | Vertex count V, edge count E, and starting vertex ID. |
| `src[i]`, `dest[i]` | `int` arrays, filled from input | Beginning and end of edge i. |
| `weight[i]` | `long long` array, filled from input | Signed cost of edge i. The same index links all three edge arrays. |
| `distance[v]` | `long long` array, initially INF | Cheapest cost found so far from the source to v. Set `distance[source] = 0`. |
| `predecessor[v]` | `int` array, initially −1 | Previous vertex on the current chosen route; −1 means none recorded. |

For an input row `2 1 -2`, its entries are `src[i]=2`, `dest[i]=1`, and `weight[i]=-2`.

IDs and counts are whole numbers, so they use `int`. Costs use signed `long long` to hold negative values and larger route sums. `INF = 1LL << 60` is a very large integer marker, not a real travel cost.

The source starts at 0 because staying there costs nothing. Other distances start at INF because no route is known yet—not because their cost is zero. Predecessors start at −1 because 0 is a valid vertex ID.

There is no `visited` array: a vertex's distance can improve on later passes.

## 4. Functions and conditions

### `main()` — read the directed edges

Read `V E`, then E rows of `u v weight`, then the source. Validate the input and call `bellman_ford(vertices, edges, source)`.

### `bellman_ford()` — initialize, relax, check, print

This `void` function prints the answer rather than returning one. It performs relaxation directly inside its loops; there is no separate relaxation helper.

The central update is:

```cpp
if (distance[u] != INF && distance[u] + weight[i] < distance[v]) {
    distance[v] = distance[u] + weight[i];
    predecessor[v] = u;
}
```

| Code | Meaning and reason |
| --- | --- |
| `distance[u] != INF` | We must know a route to u before extending it. Also prevents treating `INF + a negative weight` as a real route. |
| `distance[u] + weight[i] < distance[v]` | Update only when the full route through u is cheaper. Strict `<` leaves equal-cost ties unchanged. |
| `&&` | Both conditions must hold. C++ checks the first before doing the second. |
| `predecessor[v] = u` | Record who provides the improved route, alongside its new cost. |
| `pass = 1; pass < vertices; pass++` | Run passes 1 through V−1. For V=5, these are 1,2,3,4. |
| `i = 0; i < edges; i++` | Inspect edge indexes 0 through E−1 during each pass. |

The extra cycle-check loop uses the same improvement condition but **does not update** either array. One successful comparison is enough to report a negative cycle and `return` before printing misleading finite distances.

## 5. Algorithm in pseudocode

V is the vertex count; `←` means assignment. Use the directed edges in input order.

```text
BELLMAN_FORD(source):
    distance[0..V-1] ← INF
    predecessor[0..V-1] ← -1
    distance[source] ← 0

    FOR pass FROM 1 TO V-1:
        FOR each edge (u, v, w) IN input order:
            IF distance[u] != INF AND distance[u] + w < distance[v]:
                distance[v] ← distance[u] + w
                predecessor[v] ← u

    FOR each edge (u, v, w) IN input order:
        IF distance[u] != INF AND distance[u] + w < distance[v]:
            PRINT "Negative-weight cycle reachable from source"
            RETURN

    FOR v FROM 0 TO V-1:
        PRINT v, distance[v], predecessor[v]
    PRINT "No negative-weight cycle reachable from source"
```

## 6. Complete walkthrough: the experiment's sample

### Step 1: read the graph

The [sample input](../../examples/experiment_12.in) has five vertices, ten directed edges, and source 0. Circle labels are vertex IDs; arrow labels are costs. Crossing arrows do not create another vertex.

![The five-vertex directed sample graph, with all ten edge weights and source vertex 0.](../assets/bellman-ford/sample-graph.svg)

```text
5 10
0 1 6
0 3 7
1 2 5
1 3 8
1 4 -4
2 1 -2
3 2 -3
3 4 9
4 0 2
4 2 7
0
```

Initialize arrays in vertex order `[0,1,2,3,4]`:

```text
distance:    [0, INF, INF, INF, INF]
predecessor: [-1, -1, -1, -1, -1]
```

### Step 2: pass 1 — examine all ten edges

Use the latest distances available **at that moment**, including earlier updates in this pass.

| Edge | Candidate cost | Old destination cost | Action |
| --- | --- | --- | --- |
| 0 → 1, weight 6 | 0+6 = 6 | INF | Set distance[1]=6, predecessor[1]=0 |
| 0 → 3, weight 7 | 0+7 = 7 | INF | Set distance[3]=7, predecessor[3]=0 |
| 1 → 2, weight 5 | 6+5 = 11 | INF | Set distance[2]=11, predecessor[2]=1 |
| 1 → 3, weight 8 | 6+8 = 14 | 7 | Keep 7 |
| 1 → 4, weight −4 | 6−4 = 2 | INF | Set distance[4]=2, predecessor[4]=1 |
| 2 → 1, weight −2 | 11−2 = 9 | 6 | Keep 6 |
| 3 → 2, weight −3 | 7−3 = 4 | 11 | Set distance[2]=4, predecessor[2]=3 |
| 3 → 4, weight 9 | 7+9 = 16 | 2 | Keep 2 |
| 4 → 0, weight 2 | 2+2 = 4 | 0 | Keep 0 |
| 4 → 2, weight 7 | 2+7 = 9 | 4 | Keep 4 |

End of pass 1:

```text
distance:    [0, 6, 4, 7, 2]
predecessor: [-1, 0, 3, 0, 1]
```

### Step 3: finish the remaining passes

Every pass still checks all ten edges in the same order. Only the improvements are listed here.

| Pass | Improvement | `distance` afterward | `predecessor` afterward |
| ---: | --- | --- | --- |
| 2 | Edge 2 → 1 offers 4−2=2, replacing 6. | `[0,2,4,7,2]` | `[-1,2,3,0,1]` |
| 3 | Edge 1 → 4 offers 2−4=−2, replacing 2. | `[0,2,4,7,-2]` | `[-1,2,3,0,1]` |
| 4 | No edge offers a lower cost. | `[0,2,4,7,-2]` | `[-1,2,3,0,1]` |

**Why doesn't vertex 4 improve in pass 2?** The program checks 1 → 4 before 2 → 1. At that moment `distance[1]` is still 6. When it later becomes 2, the program does not restart the pass; edge 1 → 4 gets another chance in pass 3.

### Step 4: perform the extra negative-cycle check

Compare once more without changing the arrays. These are the candidate and recorded destination costs, in input order:

```text
Edge:        0→1  0→3  1→2  1→3  1→4  2→1  3→2  3→4  4→0  4→2
Candidate:     6    7    7   10   -2    2    4   16    0    5
Recorded:      2    7    4    7   -2    2    4   -2    0    4
```

Every candidate is equal or higher. No further improvement is possible, so no reachable negative cycle is detected.

### Step 5: print and interpret the answer

```text
Vertex  Distance from Source  Predecessor
0  0  -1
1  2  2
2  4  3
3  7  0
4  -2  1
No negative-weight cycle is reachable from the source.
```

| Destination | One cheapest route | Cost |
| --- | --- | --- |
| 0 | Stay at 0 | 0 |
| 1 | 0 → 3 → 2 → 1 | 7−3−2 = 2 |
| 2 | 0 → 3 → 2 | 7−3 = 4 |
| 3 | 0 → 3 | 7 |
| 4 | 0 → 3 → 2 → 1 → 4 | 7−3−2−4 = −2 |

For vertex 4, follow predecessors backward: **4 ← 1 ← 2 ← 3 ← 0**. Reverse that sequence to recover the route. A final distance of −2 is valid: this route has negative total cost, but there is no reachable negative cycle.

## 7. What if there is a negative cycle or an unreachable vertex?

### Reachable negative cycle

Use source 0 with edges 0 → 1 of weight 1, 1 → 2 of weight −2, and 2 → 1 of weight −2, in that order. There are three vertices, so run two passes.

| Stage | What changes | Distances |
| --- | --- | --- |
| Initially | Only the source is reachable so far. | `[0,INF,INF]` |
| Pass 1 | Set distance[1]=1, then distance[2]=−1, then distance[1]=−3. | `[0,-3,-1]` |
| Pass 2 | 0 → 1 cannot improve −3. Set distance[2]=−5, then distance[1]=−7. | `[0,-7,-5]` |
| Extra check | 0 → 1 cannot improve −7. Edge 1 → 2 offers −7−2=−9, below −5. Stop; do not update. | Unchanged |

The program prints only:

```text
Negative-weight cycle reachable from source.
```

The source reaches the cycle 1 → 2 → 1. Each repetition subtracts another 4, so there is no final cheapest cost for vertices 1 and 2.

### Unreachable vertices

With source 0 and only edge 0 → 1 of weight 4, vertex 2 stays at `INF` with predecessor −1. The output labels it `INF (Unreachable)`.

Likewise, if vertices 2 and 3 form a negative cycle but there is no route from source 0 to either, the program does **not** report it. The `distance[u] != INF` guard skips edges starting there. Its final message refers only to cycles **reachable from the source**.

## 8. Run the experiment

From the repository root:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_12_bellman_ford.cpp -o build/experiment_12_bellman_ford
./build/experiment_12_bellman_ford < examples/experiment_12.in
```

The edge list uses O(V+E) logical space. V−1 passes plus one extra scan take O(VE+V) time, including initialization. The code reserves fixed-size arrays for the classroom limits.

**Explain it aloud:** “Start with cost zero at the source and unknown costs elsewhere. Repeatedly check whether one more edge gives a cheaper route. After V−1 passes, a further possible improvement means a reachable negative cycle; otherwise the recorded distances are the cheapest costs.”
