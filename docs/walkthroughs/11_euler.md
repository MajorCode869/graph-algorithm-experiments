# Experiment 11: Euler detection, from input to output

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_11_euler.cpp)

[Flowchart to draw](../flowcharts/README.md#euler-detection) · [Postgraduate questions](../mcq/questions.md) · [Explained answers](../mcq/answers.md)

## 1. Understand the problem

Imagine walking every street exactly once. You may visit a junction multiple times. An **Euler path** uses every edge once; an **Euler circuit** also returns to its starting vertex. A circuit is therefore also an Euler path under this experiment's definitions.

The program answers whether such a walk exists. The example walks below explain the result; the program itself does not construct or print them.

## 2. Why degree and connectivity matter

The degree of a vertex is the number of edges meeting there. When a walk enters and later leaves an intermediate vertex, it uses two edges. This pairs up incident edges. An open walk can leave one unpaired edge at its starting vertex and one at its ending vertex.

We must also be able to reach every edge. Two separate groups of streets cannot be covered by one continuous walk. Vertices with no streets are irrelevant to this connectivity check.

| Non-isolated vertices connected? | Odd-degree vertices | Result |
| --- | --- | --- |
| No | Any | Neither exists |
| Yes | 0 | Circuit and path exist |
| Yes | 2 | Path exists, circuit does not |
| Yes | More than 2 | Neither exists |

The number of odd-degree vertices is always even: summing degrees counts each undirected edge twice, giving an even total.

## 3. Algorithm

1. Read each simple undirected edge and set both matrix entries to 1.
2. Sum each matrix row to calculate `degree[u]`.
3. Count vertices where `degree[u] % 2 == 1`.
4. Find the first vertex with positive degree. If none exists, use the empty-trail convention and report both.
5. Run DFS from that vertex.
6. If any positive-degree vertex was not visited, report neither.
7. Otherwise decide using the number of odd-degree vertices.

## 4. Main example: a circuit

The input edges are `0–1`, `1–2`, `2–3`, `3–0`, forming a square:

```mermaid
graph LR
    v0[0] --- v1[1]
    v1 --- v2[2]
    v2 --- v3[3]
    v3 --- v0
```

### Build and sum the matrix

```text
      0 1 2 3
0     0 1 0 1
1     1 0 1 0
2     0 1 0 1
3     1 0 1 0
```

| Vertex | Row sum | Degree | Odd? | odd_count so far |
| --- | --- | --- | --- | --- |
| 0 | 0+1+0+1 | 2 | No | 0 |
| 1 | 1+0+1+0 | 2 | No | 0 |
| 2 | 0+1+0+1 | 2 | No | 0 |
| 3 | 1+0+1+0 | 2 | No | 0 |

### Check connectivity

`connected()` chooses vertex 0 because its degree is positive. DFS visits 0, then 1, then 2, then 3. At 3, both neighbors 0 and 2 are already visited. The recursive calls return, leaving `visited = [true,true,true,true]`.

The final connectivity loop checks each vertex. Every positive-degree vertex was visited, so it returns true.

### Decide and interpret

Connected non-isolated vertices plus zero odd degrees means both an Euler circuit and an Euler path exist. One example is `0 → 1 → 2 → 3 → 0`. Check all four edges: each appears once, and start equals finish. The DFS traversal used for connectivity is not itself the Euler circuit.

## 5. Second complete example: only an open path

Input:

```text
4 3
0 1
1 2
2 3
```

The row sums give degrees `[1,2,2,1]`. The odd vertices are 0 and 3, so `odd_count = 2`. DFS from 0 visits `[0,1,2,3]`; all vertices with edges are connected. The result is:

```text
Vertex  Degree
0  1
1  2
2  2
3  1
Euler path exists, but Euler circuit does not
```

The walk `0 → 1 → 2 → 3` uses every edge once. It must start at one odd vertex and finish at the other; the reverse walk also works.

## 6. Third complete example: too many odd vertices

Input:

```text
4 3
0 1
0 2
0 3
```

Degrees are `[3,1,1,1]`. DFS reaches every vertex, but `odd_count = 4`. A single walk has only two endpoints, so four vertices cannot all have unpaired edges. Output:

```text
Vertex  Degree
0  3
1  1
2  1
3  1
Neither Euler path nor Euler circuit exists
```

## 7. Fourth complete example: even degrees, disconnected graph

Input:

```text
6 6
0 1
1 2
2 0
3 4
4 5
5 3
```

These are two separate triangles. Degrees are `[2,2,2,2,2,2]`, so the odd count is zero. However, DFS from 0 marks only `[true,true,true,false,false,false]`. Vertex 3 has positive degree and is unvisited, so `connected()` returns false. Output:

```text
Vertex  Degree
0  2
1  2
2  2
3  2
4  2
5  2
Neither Euler path nor Euler circuit exists
```

This is why the connectivity check comes before the even-degree decision.

## 8. Boundaries and code connections

`detect_euler()` counts degrees and chooses the result. `connected()` deliberately ignores degree-zero vertices. `dfs()` is only a reachability helper.

- Add an isolated vertex 4 to the square: degrees become `[2,2,2,2,0]`. DFS does not visit 4, but it has no edges to cover, so the circuit still exists.
- Input `3 0` has degrees `[0,0,0]`. No positive-degree start exists. The empty walk uses all zero edges, so this implementation reports both path and circuit.
- Self-loops and repeated edges are rejected. Simple row sums would not correctly represent degrees of arbitrary multigraphs with this 0/1 matrix.

The pairing argument explains necessity. For sufficiency, a connected graph with all-even degrees can be covered by forming closed trails and joining them wherever unused edges remain. With exactly two odd vertices, imagine adding one temporary edge between them: all degrees become even, so a circuit exists; removing the temporary edge opens that circuit into a path.

Time and matrix space are O(V²), with O(V) extra degree, visited, and recursion storage, within the fixed program limits.

**Teach it back:** Are we using every vertex exactly once? No, every edge. Can a disconnected graph with even degrees have an Euler circuit covering all edges? No. Why are isolated vertices ignored? They add no edge to the walk.

## Run the main example yourself

From the repository root, compile and run:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_11_euler.cpp -o build/experiment_11_euler
./build/experiment_11_euler < examples/experiment_11.in
```

Complete sample input:

```text
4 4
0 1
1 2
2 3
3 0
```

Expected output (trailing spaces are omitted):

```text
Vertex  Degree
0  2
1  2
2  2
3  2
Euler circuit exists
Euler path exists
```

Before running, cover the final answer and predict each step on paper. Then explain one changed variable at a time using the walkthrough above.
