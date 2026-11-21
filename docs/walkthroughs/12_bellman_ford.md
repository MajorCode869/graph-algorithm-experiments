# Experiment 12: Bellman–Ford, from input to output

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_12_bellman_ford.cpp)

[Flowchart to draw](../flowcharts/README.md#bellman-ford) · [Postgraduate questions](../mcq/questions.md) · [Explained answers](../mcq/answers.md)

## 1. Understand the problem

Starting at vertex 0, find the cheapest route to every vertex. Roads are directed and can have negative costs. Think of a negative edge as a travel credit. A negative cycle is a loop whose total credit exceeds its cost: repeating it makes the total smaller without limit.

Bellman–Ford keeps improving route estimates. It also checks whether a negative cycle is reachable from the chosen source.

## 2. Input and state

There are five vertices and ten directed edges, processed in this exact input order:

| Index | Edge | Weight |
| --- | --- | --- |
| 0 | 0 → 1 | 6 |
| 1 | 0 → 3 | 7 |
| 2 | 1 → 2 | 5 |
| 3 | 1 → 3 | 8 |
| 4 | 1 → 4 | −4 |
| 5 | 2 → 1 | −2 |
| 6 | 3 → 2 | −3 |
| 7 | 3 → 4 | 9 |
| 8 | 4 → 0 | 2 |
| 9 | 4 → 2 | 7 |

`src`, `dest`, and `weight` store these columns in parallel arrays. `distance[v]` stores the cheapest route found so far; `predecessor[v]` stores the previous vertex on that route.

```text
vertex:       0    1    2    3    4
distance:     0  INF  INF  INF  INF
predecessor: -1   -1   -1   -1   -1
```

## 3. Algorithm and the meaning of relaxation

For edge `u → v` of weight w, ask: “Can I get to u and then take this road for less than the current price of reaching v?”

```text
if distance[u] is not INF:
    candidate = distance[u] + w
    if candidate < distance[v]:
        distance[v] = candidate
        predecessor[v] = u
```

This improvement is called **relaxation**. Equal costs do not change the predecessor because the comparison is strictly `<`.

### Pseudocode

V is the vertex count; `←` means assignment; INF means unreachable so far. Use the directed edges in input order and the chosen source.

```text
BELLMAN_FORD(source):
    distance[0..V-1] ← INF
    predecessor[0..V-1] ← -1
    distance[source] ← 0

    FOR pass FROM 1 TO V-1:
        FOR each directed edge (u, v, w) IN input order:
            IF distance[u] != INF AND distance[u] + w < distance[v]:
                distance[v] ← distance[u] + w
                predecessor[v] ← u

    FOR each directed edge (u, v, w) IN input order:
        IF distance[u] != INF AND distance[u] + w < distance[v]:
            PRINT "Negative-weight cycle reachable from source"
            RETURN                         // Do not print finite answers.

    FOR v FROM 0 TO V-1:
        PRINT v, distance[v], predecessor[v] // INF means unreachable.
    PRINT "No negative-weight cycle reachable from source"
```

Updates happen immediately within each pass. The extra cycle-check scan only compares; it does not change distances.

Five vertices means four passes. The program performs all four, even if a pass makes no changes.

## 4. Pass 1: inspect all ten edges

Candidate arithmetic uses the values available **at that moment** in the pass.

| Edge | Candidate | Destination's old distance | Decision |
| --- | --- | --- | --- |
| 0 → 1 | 0+6 = 6 | INF | Set distance[1]=6, predecessor[1]=0 |
| 0 → 3 | 0+7 = 7 | INF | Set distance[3]=7, predecessor[3]=0 |
| 1 → 2 | 6+5 = 11 | INF | Set distance[2]=11, predecessor[2]=1 |
| 1 → 3 | 6+8 = 14 | 7 | Keep 7 |
| 1 → 4 | 6−4 = 2 | INF | Set distance[4]=2, predecessor[4]=1 |
| 2 → 1 | 11−2 = 9 | 6 | Keep 6 |
| 3 → 2 | 7−3 = 4 | 11 | Set distance[2]=4, predecessor[2]=3 |
| 3 → 4 | 7+9 = 16 | 2 | Keep 2 |
| 4 → 0 | 2+2 = 4 | 0 | Keep 0 |
| 4 → 2 | 2+7 = 9 | 4 | Keep 4 |

End of pass 1:

```text
distance:    [0, 6, 4, 7, 2]
predecessor: [-1, 0, 3, 0, 1]
```

## 5. Pass 2: vertex 1 improves

| Edge | Candidate | Destination's old distance | Decision |
| --- | --- | --- | --- |
| 0 → 1 | 0+6 = 6 | 6 | Keep |
| 0 → 3 | 0+7 = 7 | 7 | Keep |
| 1 → 2 | 6+5 = 11 | 4 | Keep |
| 1 → 3 | 6+8 = 14 | 7 | Keep |
| 1 → 4 | 6−4 = 2 | 2 | Keep |
| 2 → 1 | 4−2 = 2 | 6 | Set distance[1]=2, predecessor[1]=2 |
| 3 → 2 | 7−3 = 4 | 4 | Keep |
| 3 → 4 | 7+9 = 16 | 2 | Keep |
| 4 → 0 | 2+2 = 4 | 0 | Keep |
| 4 → 2 | 2+7 = 9 | 4 | Keep |

End of pass 2:

```text
distance:    [0, 2, 4, 7, 2]
predecessor: [-1, 2, 3, 0, 1]
```

Edge 1 → 4 was already checked before 2 → 1 improved vertex 1. It must wait until the next pass to use that cheaper route. This corrects the intermediate pass table in the handout.

## 6. Pass 3: vertex 4 improves

| Edge | Candidate | Destination's old distance | Decision |
| --- | --- | --- | --- |
| 0 → 1 | 0+6 = 6 | 2 | Keep |
| 0 → 3 | 0+7 = 7 | 7 | Keep |
| 1 → 2 | 2+5 = 7 | 4 | Keep |
| 1 → 3 | 2+8 = 10 | 7 | Keep |
| 1 → 4 | 2−4 = −2 | 2 | Set distance[4]=−2; predecessor stays 1 |
| 2 → 1 | 4−2 = 2 | 2 | Keep |
| 3 → 2 | 7−3 = 4 | 4 | Keep |
| 3 → 4 | 7+9 = 16 | −2 | Keep |
| 4 → 0 | −2+2 = 0 | 0 | Keep |
| 4 → 2 | −2+7 = 5 | 4 | Keep |

End of pass 3:

```text
distance:    [0, 2, 4, 7, -2]
predecessor: [-1, 2, 3, 0, 1]
```

## 7. Pass 4 and the extra cycle check

Pass 4 does not improve anything. The following comparisons occur once in pass 4 and again during the final read-only cycle check:

| Edge | Candidate | Recorded destination distance | Smaller? |
| --- | --- | --- | --- |
| 0 → 1 | 6 | 2 | No |
| 0 → 3 | 7 | 7 | No |
| 1 → 2 | 7 | 4 | No |
| 1 → 3 | 10 | 7 | No |
| 1 → 4 | −2 | −2 | No |
| 2 → 1 | 2 | 2 | No |
| 3 → 2 | 4 | 4 | No |
| 3 → 4 | 16 | −2 | No |
| 4 → 0 | 0 | 0 | No |
| 4 → 2 | 5 | 4 | No |

No reachable negative cycle is detected. The final arrays are unchanged from pass 3.

## 8. Explain the final distances with actual routes

| Destination | One shortest route | Cost | Printed predecessor |
| --- | --- | --- | --- |
| 0 | Stay at 0 | 0 | −1 |
| 1 | 0 → 3 → 2 → 1 | 7−3−2 = 2 | 2 |
| 2 | 0 → 3 → 2 | 7−3 = 4 | 3 |
| 3 | 0 → 3 | 7 | 0 |
| 4 | 0 → 3 → 2 → 1 → 4 | 7−3−2−4 = −2 | 1 |

To reconstruct the last route by hand, follow predecessors backward: `4 ← 1 ← 2 ← 3 ← 0`, then reverse the sequence. The program prints predecessors, not full routes.

## 9. Second complete example: a reachable negative cycle

Input:

```text
3 3
0 1 1
1 2 -2
2 1 -2
0
```

The cycle `1 → 2 → 1` costs −4.

| Stage | Edge calculation / update | distance afterward |
| --- | --- | --- |
| Initial | Source 0 | `[0,INF,INF]` |
| Pass 1, 0 → 1 | 0+1 = 1 | `[0,1,INF]` |
| Pass 1, 1 → 2 | 1−2 = −1 | `[0,1,-1]` |
| Pass 1, 2 → 1 | −1−2 = −3 | `[0,-3,-1]` |
| Pass 2, 0 → 1 | 1 is not below −3 | `[0,-3,-1]` |
| Pass 2, 1 → 2 | −3−2 = −5 | `[0,-3,-5]` |
| Pass 2, 2 → 1 | −5−2 = −7 | `[0,-7,-5]` |
| Extra check, 0 → 1 | 1 is not below −7 | unchanged |
| Extra check, 1 → 2 | −7−2 = −9 is below −5 | Detect cycle; do not update |

Output:

```text
Negative-weight cycle reachable from source.
```

## 10. Why it works and common mistakes

Without a reachable negative cycle, a shortest route can be chosen without repeated vertices, so it has at most V−1 edges. After p full passes, routes using at most p edges have had enough opportunities to propagate their costs. Immediate updates may propagate farther in one pass, but never require more passes. An improvement after V−1 passes therefore reveals a reachable negative cycle.

The `distance[u] != INF` guard ensures a route exists before extending it. It also prevents an unreachable negative cycle from triggering the warning. Negative weights alone are allowed; only a reachable cycle with negative total creates this problem.

Time is O(VE + V), including initialization. Logical space is O(V+E), reserved as fixed-capacity arrays in this program.

**Teach it back:** Why isn't one pass enough? A helpful edge may appear before the edge that makes its start reachable or cheaper. Why not update during the extra check? That check only needs to establish that another improvement is possible.

## Run the main example yourself

From the repository root, compile and run:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_12_bellman_ford.cpp -o build/experiment_12_bellman_ford
./build/experiment_12_bellman_ford < examples/experiment_12.in
```

Complete sample input:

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

Expected output (trailing spaces are omitted):

```text
Vertex  Distance from Source  Predecessor
0  0  -1
1  2  2
2  4  3
3  7  0
4  -2  1
No negative-weight cycle is reachable from the source.
```

Before running, cover the final answer and predict each step on paper. Then explain one changed variable at a time using the walkthrough above.
