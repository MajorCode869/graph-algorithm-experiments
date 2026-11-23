# Experiment 13: Floyd–Warshall shortest paths

[C++ program](../../src/experiment_13_floyd_warshall.cpp) · [All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [Flowchart](../flowcharts/README.md#floyd-warshall) · [MCQs](../mcq/questions.md)

## 1. What are we finding?

**Find the minimum travel cost from every vertex to every other vertex.** Bellman–Ford starts from one chosen source; Floyd–Warshall answers for all starting vertices in one table.

Row i, column j means **“cheapest cost from i to j.”** The graph is directed: a route from 0 to 1 does not guarantee a route from 1 to 0. Add edge weights to get a route's cost; “shortest” means cheapest, not necessarily fewest edges.

The program prints the final distance table. It does not store predecessors or print the actual routes.

## 2. The idea: would a stopover make the route cheaper?

Suppose edge 0 → 1 costs 5 and edge 1 → 2 costs 3. Even without a direct edge 0 → 2, we can travel:

```text
0 ──cost 5──→ 1 ──cost 3──→ 2
              stopover
Total cost from 0 to 2 = 5 + 3 = 8
```

The same question works for any starting vertex i, destination j, and stopover k:

```text
             first part     second part
Route:          i → k     +     k → j
Candidate cost = distance[i][k] + distance[k][j]
```

If both parts exist and their sum is cheaper than the current i → j cost, replace it. The parts may themselves contain earlier stopovers; they do not have to be direct edges.

### What do `k`, `i`, and `j` mean?

| Variable | Meaning | What stays fixed while it is used? |
| --- | --- | --- |
| `k` | Newly allowed intermediate vertex: the stopover | Keep k fixed while checking every start/destination pair. |
| `i` | Starting vertex: matrix row | Keep i fixed while scanning destinations in that row. |
| `j` | Destination vertex: matrix column | Move across the row, one destination at a time. |

All three are **vertex IDs**, not costs. For four vertices, each ranges from 0 through 3.

### Why must `k` be the outer loop?

Finish using one stopover for every pair before allowing the next. After stage k, routes may use vertices **0 through k as intermediate stops**. Starting and ending vertices can be any vertices throughout.

For example, stage k=1 discovers 0 → 1 → 2 with cost 8. Stage k=2 can then extend that known route to 3. Keeping k outermost ensures these earlier results are ready when later stages need them.

There are **V stages**, one per possible stopover. This is different from Bellman–Ford's V−1 passes through an edge list. Here each stage checks V×V start/destination pairs.

### Negative weights and negative cycles

A negative weight acts like a credit and is allowed. A **negative cycle** is a directed loop whose weights add to less than zero. Repeating it keeps reducing the cost, so affected routes have no finite cheapest price.

The diagonal entry `distance_table[v][v]` is the cost of going from v back to itself. It starts at 0: staying put costs nothing. **If it becomes negative, we have found a negative cycle.** This program checks after each complete k stage and stops with a warning if one is found.

## 3. Data structures: what the code remembers

| Variable | Type and initial value | Meaning |
| --- | --- | --- |
| `vertices` | `int`, read from input | Vertex count V; valid IDs are 0 through V−1. |
| `distance_table[i][j]` | `long long` matrix, filled from input | Initially a direct-edge cost; later the best known total route cost from i to j. |
| `INF` | Large `long long` constant | Marks “no known route.” It is not a real travel cost. |
| `k`, `i`, `j` | `int` loop variables, each starting at 0 | Stopover, starting vertex, and destination. |
| `through_k` | `long long`, calculated for each reachable pair of parts | Candidate cost of going from i to j through k. |

IDs and counts use `int`. Costs use signed `long long` to support negative weights, route sums, and the large marker `INF = 1LL << 60` (2⁶⁰).

**How is the matrix initialized?** `main()` reads every active cell before calling the algorithm:

- A number is a direct-edge cost. Zero can be a real zero-cost edge.
- `INF` means no direct edge. The handout's `999` is also accepted as this marker, so 999 is reserved in the input.
- Every diagonal cell must be 0.

The matrix has capacity 100×100; loops use the actual input size. There is no `visited` array: we repeatedly improve costs between pairs, rather than mark vertices as explored.

## 4. Functions and conditions

### `read_weight(weight)` — fill one matrix cell

It reads a text token because an entry can be a number or `INF`. It converts `INF` or `999` to the large internal marker; otherwise it parses a bounded integer and rejects extra characters such as `12abc`.

Its return type `bool` reports success. The parameter `long long &weight` is a reference: assigning to it fills the caller's matrix cell.

### `floyd_warshall(vertices)` — try stopovers and update costs

The three loops repeatedly apply this check:

```cpp
if (distance_table[i][k] != INF && distance_table[k][j] != INF) {
    long long through_k = distance_table[i][k] + distance_table[k][j];
    if (through_k < distance_table[i][j]) {
        distance_table[i][j] = through_k;
    }
}
```

| Condition | Why it is needed |
| --- | --- |
| `i < vertices` (also for k and j) | Scan valid IDs 0..V−1; V itself is not a valid index. |
| Both entries `!= INF` | We must be able to reach k from i **and** j from k. Never add the marker as though it were a real cost. |
| `through_k < distance_table[i][j]` | Replace only with a cheaper route; an equal or worse candidate changes nothing. |
| `distance_table[v][v] < 0` | A negative return-trip cost proves a negative cycle. |

`&&` means both parts must exist. The function returns `void`: it updates the matrix and prints the result. If a negative cycle is found, `return` stops it before it prints temporary values as final shortest distances.

### `main()` — read, validate, then calculate

It reads V and the V×V matrix, calling `read_weight(distance_table[i][j])` for each cell. **That call fills the cell even though it appears inside an `if`:** the condition checks whether reading failed or a diagonal value is invalid.

After all cells are filled and validated, `main()` calls `floyd_warshall(vertices)`.

## 5. Algorithm in pseudocode

`←` means assignment. Begin with the validated input matrix.

```text
FLOYD_WARSHALL:
    FOR k FROM 0 TO V-1:
        FOR i FROM 0 TO V-1:
            FOR j FROM 0 TO V-1:
                IF distance_table[i][k] != INF AND distance_table[k][j] != INF:
                    through_k ← distance_table[i][k] + distance_table[k][j]
                    IF through_k < distance_table[i][j]:
                        distance_table[i][j] ← through_k

        FOR v FROM 0 TO V-1:                // After the entire k stage.
            IF distance_table[v][v] < 0:
                PRINT "Negative-weight cycle; no finite distance matrix"
                RETURN

    PRINT distance_table, showing INF for unreachable pairs
    PRINT "No negative-weight cycle exists"
```

## 6. Complete walkthrough: the experiment's sample

### Step 1: read the graph and matrix

Circle labels are vertex IDs; arrow labels are costs. Each arrow is one-way.

![Directed sample graph: 0 to 1 costs 5, 1 to 2 costs 3, 2 to 3 costs 1, 0 to 3 costs 10, and 3 to 1 costs minus 2.](../assets/floyd-warshall/sample-graph.svg)

The [sample input](../../examples/experiment_13.in) is:

```text
4
0 5 INF 10
INF 0 3 INF
INF INF 0 1
INF -2 INF 0
```

Row 0 says we can directly reach 1 for 5 and 3 for 10. Its INF at column 2 means no direct edge 0 → 2. The −2 at row 3, column 1 is a real edge cost.

### Step 2: k=0 — try vertex 0 as a stopover

For every i,j pair, ask whether i → 0 → j helps. No other vertex can reach 0, so rows 1–3 fail the first INF check. Row 0 gets only equal candidates, such as `0+5=5` for destination 1.

No value changes; the matrix remains the input matrix. The diagonal is `[0,0,0,0]`, so continue.

### Step 3: k=1 — see exactly how i and j move

Hold **k=1** fixed. Start at **i=0**, then scan all destinations:

| k | i | j | Candidate through k | Decision |
| ---: | ---: | ---: | --- | --- |
| 1 | 0 | 0 | 0→1 exists, but 1→0 is INF. | Skip: second part missing. |
| 1 | 0 | 1 | 5+0=5 | Equal to 5: keep. |
| 1 | 0 | 2 | 5+3=8 | Replace INF with 8. |
| 1 | 0 | 3 | 0→1 exists, but 1→3 is INF. | Skip: second part missing. |

Next, j becomes 4, so `j < 4` fails. Increase i to 1 and **restart j at 0**. Then do the same for i=2 and i=3. k stays 1 throughout these 16 pair checks.

At i=3, j=2, the route 3 → 1 → 2 costs `−2+3=1`, replacing INF. These are the only two improvements in this stage:

```text
        to 0   1   2   3
from 0     0   5   8  10
from 1   INF   0   3 INF
from 2   INF INF   0   1
from 3   INF  -2   1   0
```

After all rows finish, check the diagonal. It is still all zero. Now increase k to 2 and restart i and j at 0.

### Step 4: k=2 — reuse a route we already improved

The route 0 → 2 now costs 8, thanks to the previous stage. Using vertex 2 as a stopover gives:

| i → j | Candidate through 2 | Old cost | Action |
| --- | --- | --- | --- |
| 0 → 3 | 8+1=9 | 10 | Replace with 9: route 0 → 1 → 2 → 3. |
| 1 → 3 | 3+1=4 | INF | Replace with 4: route 1 → 2 → 3. |

All other pairs are skipped or offer no improvement. For example, 3 → 2 → 3 costs `1+1=2`, which is worse than staying at 3 for 0.

```text
        to 0   1   2   3
from 0     0   5   8   9
from 1   INF   0   3   4
from 2   INF INF   0   1
from 3   INF  -2   1   0
```

The diagonal is still all zero: continue.

### Step 5: k=3 — finish the last stopover

Only 2 → 1 improves: going through 3 costs `1+(−2)=−1`, replacing INF. Trying 0 → 3 → 1 costs `9−2=7`, which is worse than the current 5, so keep 5.

```text
        to 0   1   2   3
from 0     0   5   8   9
from 1   INF   0   3   4
from 2   INF  -1   0   1
from 3   INF  -2   1   0
```

The diagonal remains zero. k becomes 4, so `k < 4` fails and the algorithm finishes.

This example made **4×4×4 = 64 pair checks, but only 5 successful updates**. Checking a route does not mean its cost must change. The separate diagonal checks happen after each stage.

### Step 6: print and understand the answer

```text
All-Pairs Shortest-Path Distance Matrix:
0 5 8 9
INF 0 3 4
INF -1 0 1
INF -2 1 0
No negative-weight cycle exists.
```

| Entry | Meaning |
| --- | --- |
| Row 0, column 3 = 9 | Cheapest route 0 → 1 → 2 → 3 costs 5+3+1=9. |
| Row 2, column 1 = −1 | Route 2 → 3 → 1 costs 1−2=−1. |
| Rows 1,2,3, column 0 = INF | None of those vertices can reach 0. |
| Diagonal entries = 0 | Staying at each vertex costs 0; no negative return trip was found. |

The cycle 1 → 2 → 3 → 1 costs `3+1−2=2`, so the negative edge −2 does not create a negative cycle. The routes above explain the numbers; the program prints distances only.

## 7. What happens with a negative cycle?

Try this complete input:

```text
2
0 -2
1 0
```

There are edges 0 → 1 costing −2 and 1 → 0 costing 1. Their cycle costs −1. Trace the first stage, k=0:

| i,j | Candidate through 0 | Current value | Action |
| --- | --- | --- | --- |
| 0,0 | 0+0=0 | 0 | Keep. |
| 0,1 | 0−2=−2 | −2 | Keep. |
| 1,0 | 1+0=1 | 1 | Keep. |
| 1,1 | 1−2=−1 | 0 | Replace with −1. |

The diagonal check now finds `distance_table[1][1] = -1`. The program stops **before k=1** and prints:

```text
Negative-weight cycle exists.
A finite shortest-distance matrix cannot be reported.
```

Going around that cycle again gives −2, then −3, and so on: no minimum exists for affected routes. This implementation reports a warning for the whole matrix; unaffected pairs can still have finite distances. Because all starting vertices are considered, it detects negative cycles even in a separate component.

## 8. Run the experiment

From the repository root:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_13_floyd_warshall.cpp -o build/experiment_13_floyd_warshall
./build/experiment_13_floyd_warshall < examples/experiment_13.in
```

V stopovers × V starting vertices × V destinations gives O(V³) time. The matrix uses O(V²) logical space within its fixed capacity. The V diagonal checks per stage do not change the overall time bound.

**Explain it aloud:** “For each possible stopover k, check every start i and destination j. If both parts exist and going through k is cheaper, update the cost. A negative diagonal reveals a negative cycle; otherwise the final table gives the cheapest costs between every pair.”
