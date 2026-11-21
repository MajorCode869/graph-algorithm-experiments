# Experiment 13: Floyd–Warshall, from input to output

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_13_floyd_warshall.cpp)

[Flowchart to draw](../flowcharts/README.md#floyd-warshall) · [Postgraduate questions](../mcq/questions.md) · [Explained answers](../mcq/answers.md)

## 1. Understand the problem

Build a cheapest-travel-cost table for **every ordered pair** of cities. Unlike Bellman–Ford, there is no single source input. Row i, column j answers: “What is the cheapest route from i to j?”

The everyday idea is to try stopovers. Could travelling from i to j through city k improve the best route we already know?

```mermaid
graph LR
    v0[0] -->|5| v1[1]
    v0 -->|10| v3[3]
    v1 -->|3| v2[2]
    v2 -->|1| v3
    v3 -->|-2| v1
```

## 2. Read the initial matrix

Input starts with `4`, then four rows of four entries. A zero diagonal represents a zero-length route to the same vertex. `INF` means there is no known route. The program also accepts 999 as an input sentinel for a missing edge.

```text
       to 0   1   2   3
from 0    0   5 INF  10
from 1  INF   0   3 INF
from 2  INF INF   0   1
from 3  INF  -2 INF   0
```

For example, 3 → 1 costs −2, but 1 → 3 has no direct edge. Direction matters.

## 3. Algorithm

### Pseudocode

V is the vertex count; `←` means assignment. Start with the validated directed weight matrix in `distance_table`, with zero diagonal and INF for absent edges.

```text
FLOYD_WARSHALL:
    FOR k FROM 0 TO V-1:
        FOR i FROM 0 TO V-1:
            FOR j FROM 0 TO V-1:
                IF distance_table[i][k] != INF AND distance_table[k][j] != INF:
                    through_k ← distance_table[i][k] + distance_table[k][j]
                    IF through_k < distance_table[i][j]:
                        distance_table[i][j] ← through_k

        FOR v FROM 0 TO V-1:                // After this entire k stage.
            IF distance_table[v][v] < 0:
                PRINT "Negative-weight cycle; no finite distance matrix"
                RETURN

    PRINT distance_table, showing INF for unreachable pairs
    PRINT "No negative-weight cycle exists"
```

The code uses three loops in the order **k, i, j**. At the end of stage k, paths may use vertices 0 through k as intermediate stops. Start and end vertices can be any vertices throughout.

## 4. Stage k = 0

Try vertex 0 as a stopover for all 16 pairs. No other vertex can reach 0, so rows 1–3 fail the finite-subpath check when routing through 0. Row 0 only gets equal candidates such as `0+5 = 5`. Nothing improves.

```text
0    5  INF   10
INF  0    3  INF
INF INF   0    1
INF -2  INF    0
```

Diagonal: `[0,0,0,0]`. Continue.

## 5. Stage k = 1

The code tries all 16 pairs again, now allowing vertex 1 as an additional stopover. Exactly two entries improve:

| Pair | Candidate through 1 | Old cost | New cost | Route |
| --- | --- | --- | --- | --- |
| 0 → 2 | 5+3 = 8 | INF | 8 | 0 → 1 → 2 |
| 3 → 2 | −2+3 = 1 | INF | 1 | 3 → 1 → 2 |

All other pairs either lack a subroute or have no strictly smaller candidate. Result:

```text
0    5    8   10
INF  0    3  INF
INF INF   0    1
INF -2    1    0
```

Diagonal: `[0,0,0,0]`. Continue.

## 6. Stage k = 2

Allow vertex 2 as a stopover. Two entries improve:

| Pair | Candidate through 2 | Old cost | New cost | Route |
| --- | --- | --- | --- | --- |
| 0 → 3 | 8+1 = 9 | 10 | 9 | 0 → 1 → 2 → 3 |
| 1 → 3 | 3+1 = 4 | INF | 4 | 1 → 2 → 3 |

Notice that `distance_table[0][2] = 8` already includes the stopover at 1 from the previous stage. We combine previously improved routes, not just original edges.

Trying 3 → 3 through 2 gives `1+1 = 2`, which is worse than staying at 3 for zero. The matrix becomes:

```text
0    5    8    9
INF  0    3    4
INF INF   0    1
INF -2    1    0
```

Diagonal: `[0,0,0,0]`. Continue.

## 7. Stage k = 3

Allow vertex 3 as a stopover. One entry improves:

| Pair | Candidate through 3 | Old cost | New cost | Route |
| --- | --- | --- | --- | --- |
| 2 → 1 | 1+(−2) = −1 | INF | −1 | 2 → 3 → 1 |

Other finite candidates do not improve their destinations. For example, 0 → 1 through 3 costs `9−2 = 7`, worse than 5; 1 → 1 through 3 costs `4−2 = 2`, worse than 0.

Final matrix:

```text
0    5    8    9
INF  0    3    4
INF -1    0    1
INF -2    1    0
```

Diagonal: `[0,0,0,0]`. There is no negative cycle. All four stages are complete.

## 8. Interpret every part of the answer

| Start | Explanation of its final row |
| --- | --- |
| 0 | Stay for 0; reach 1 directly for 5; reach 2 via 1 for 8; reach 3 via 1 and 2 for 9 |
| 1 | Cannot reach 0; stay for 0; reach 2 directly for 3; reach 3 via 2 for 4 |
| 2 | Cannot reach 0; reach 1 via 3 for −1; stay for 0; reach 3 directly for 1 |
| 3 | Cannot reach 0; reach 1 directly for −2; reach 2 via 1 for 1; stay for 0 |

The cycle `1 → 2 → 3 → 1` costs `3+1−2 = 2`, so the negative edge does not produce a negative cycle. The program stores distances only; the routes above are reconstructed by reasoning about the graph.

## 9. Second complete example: a negative cycle

Input:

```text
2
0 -2
1 0
```

The loop `0 → 1 → 0` costs −2+1 = −1. Trace stage k = 0 in the exact i,j order:

| i,j | Candidate via 0 | Old entry | Action |
| --- | --- | --- | --- |
| 0,0 | 0+0 = 0 | 0 | Keep |
| 0,1 | 0−2 = −2 | −2 | Keep |
| 1,0 | 1+0 = 1 | 1 | Keep |
| 1,1 | 1−2 = −1 | 0 | Replace with −1 |

Matrix after this stage:

```text
0  -2
1  -1
```

The diagonal check finds `distance_table[1][1] = -1`. The program stops here, before k = 1, and prints:

```text
Negative-weight cycle exists.
A finite shortest-distance matrix cannot be reported.
```

Repeating the loop would give costs −1, −2, −3, and so on. Pairs affected by a reachable negative cycle have no finite minimum. This implementation warns about the whole matrix instead of identifying each affected pair; unaffected pairs may still have well-defined distances.

## 10. Why it works and common mistakes

At each stage, a shortest route either avoids the newly allowed vertex k or passes through it. A route through k combines a best route from i to k with one from k to j using previously allowed intermediate vertices. Taking the cheaper alternative gives the next stage. That is why k must be outermost in this implementation.

The reachability guards prevent adding INF to a weight. Use zero only for actual zero-cost connections or the diagonal. Because the graph is directed, a matrix does not need to be symmetric. Floyd–Warshall detects negative cycles anywhere in the graph, unlike Bellman–Ford's source-restricted check.

The three loops take O(V³) time, and the matrix takes O(V²) logical space, within the program's fixed capacity. The additional diagonal checks take O(V²) total time and do not change the overall bound.

**Teach it back:** Why can 0 → 3 improve from 10 to 9 without a new direct edge? A multiedge route is cheaper. What does a negative diagonal mean? Travelling from a vertex back to itself has negative cost, revealing a negative cycle.

## Run the main example yourself

From the repository root, compile and run:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_13_floyd_warshall.cpp -o build/experiment_13_floyd_warshall
./build/experiment_13_floyd_warshall < examples/experiment_13.in
```

Complete sample input:

```text
4
0 5 INF 10
INF 0 3 INF
INF INF 0 1
INF -2 INF 0
```

Expected output (trailing spaces are omitted):

```text
All-Pairs Shortest-Path Distance Matrix:
0 5 8 9
INF 0 3 4
INF -1 0 1
INF -2 1 0
No negative-weight cycle exists.
```

Before running, cover the final answer and predict each step on paper. Then explain one changed variable at a time using the walkthrough above.
