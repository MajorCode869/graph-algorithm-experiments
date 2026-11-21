# Experiment 8: BFS and DFS, from input to output

[All walkthroughs](../explain_it_simply.md#complete-worked-examples) · [C++ program](../../src/experiment_08_bfs_dfs.cpp)

[Flowchart to draw](../flowcharts/README.md#bfs) · [Postgraduate questions](../mcq/questions.md) · [Explained answers](../mcq/answers.md)

## 1. Understand the problem

Imagine rooms connected by doors. Starting in room 0, we want to visit every reachable room once. BFS visits rooms in order of their distance in number of doors from the start. DFS follows one branch until it cannot go farther, then returns to explore alternatives.

The sample has six vertices and these seven undirected edges:

```mermaid
graph TD
    v0[0] --- v1[1]
    v0 --- v2[2]
    v1 --- v3[3]
    v1 --- v4[4]
    v2 --- v4
    v3 --- v5[5]
    v4 --- v5
```

The first input line is `6 7`. The next `0` means undirected. After the seven edge pairs, the final `0` is the starting vertex. The complete input and output are at the bottom of this page.

## 2. Build the adjacency matrix

Begin with all zeros. For edge `0 1`, set both `graph[0][1]` and `graph[1][0]` to 1. Repeat for every edge. Rows are starting vertices and columns are destinations:

```text
      0 1 2 3 4 5
0     0 1 1 0 0 0
1     1 0 0 1 1 0
2     1 0 0 0 1 0
3     0 1 0 0 0 1
4     0 1 1 0 0 1
5     0 0 0 1 1 0
```

For example, row 4 says vertex 4 has neighbors 1, 2, and 5. Every neighbor loop runs from 0 upward, so traversal order is predictable.

## 3. BFS algorithm

`waiting` is the queue array. `front` points to the next item to remove; `rear` points to the next free position. Only entries from `front` through `rear - 1` are still waiting. Removal advances `front`; it does not erase or shift array entries.

### BFS pseudocode

V is the number of vertices; `←` means assignment. Use the matrix built above and a valid starting vertex.

```text
BFS(start):
    visited[0..V-1] ← false
    front ← 0
    rear ← 0
    visited[start] ← true
    waiting[rear] ← start
    rear ← rear + 1

    WHILE front < rear:
        u ← waiting[front]
        front ← front + 1
        PRINT u
        FOR v FROM 0 TO V-1:
            IF graph[u][v] = 1 AND visited[v] = false:
                visited[v] ← true           // Mark before queuing.
                waiting[rear] ← v
                rear ← rear + 1
```

### Complete BFS dry run

Each row shows the state **after** processing the stated vertex. “Discovered” includes queued vertices, even before they are printed.

| Action | Newly queued | Queue remaining | front | rear | Discovered | Printed so far |
| --- | --- | --- | --- | --- | --- | --- |
| Initialize with 0 | 0 | `[0]` | 0 | 1 | `{0}` | none |
| Remove 0; inspect 1, 2 | 1, 2 | `[1,2]` | 1 | 3 | `{0,1,2}` | `0` |
| Remove 1; inspect 0, 3, 4 | 3, 4 | `[2,3,4]` | 2 | 5 | `{0,1,2,3,4}` | `0 1` |
| Remove 2; inspect 0, 4 | none | `[3,4]` | 3 | 5 | unchanged | `0 1 2` |
| Remove 3; inspect 1, 5 | 5 | `[4,5]` | 4 | 6 | `{0,1,2,3,4,5}` | `0 1 2 3` |
| Remove 4; inspect 1, 2, 5 | none | `[5]` | 5 | 6 | unchanged | `0 1 2 3 4` |
| Remove 5; inspect 3, 4 | none | `[]` | 6 | 6 | unchanged | `0 1 2 3 4 5` |

Vertex 4 is not queued again from vertex 2 because it was marked when vertex 1 discovered it. The distance levels are `{0}`, then `{1,2}`, then `{3,4}`, then `{5}`.

## 4. DFS algorithm

### DFS pseudocode

Define the recursive helper, then call it with a fresh visited array, independent of BFS's array. Recursive calls share that array.

```text
DFS(u, visited):
    visited[u] ← true
    PRINT u
    FOR v FROM 0 TO V-1:
        IF graph[u][v] = 1 AND visited[v] = false:
            DFS(v, visited)                 // Finish this call, then resume.
    RETURN

START_DFS(start):
    visited[0..V-1] ← false
    DFS(start, visited)
```

### Complete DFS dry run

The call stack is the chain of unfinished function calls. Its rightmost entry is currently running.

| Action | Call stack after action | Printed so far |
| --- | --- | --- |
| Enter 0; its first unvisited neighbor is 1 | `[0]` | `0` |
| Enter 1; skip visited 0 and choose 3 | `[0,1]` | `0 1` |
| Enter 3; skip visited 1 and choose 5 | `[0,1,3]` | `0 1 3` |
| Enter 5; skip visited 3 and choose 4 | `[0,1,3,5]` | `0 1 3 5` |
| Enter 4; skip visited 1 and choose 2 | `[0,1,3,5,4]` | `0 1 3 5 4` |
| Enter 2; neighbors 0 and 4 are visited | `[0,1,3,5,4,2]` | `0 1 3 5 4 2` |
| Return from 2 to 4; 4's remaining neighbor 5 is visited | `[0,1,3,5,4]` | unchanged |
| Return from 4 to 5; no more neighbors | `[0,1,3,5]` | unchanged |
| Return from 5 to 3; no more neighbors | `[0,1,3]` | unchanged |
| Return from 3 to 1; 1's remaining neighbor 4 is visited | `[0,1]` | unchanged |
| Return from 1 to 0; 0's remaining neighbor 2 is visited | `[0]` | unchanged |
| Return from 0; traversal is finished | `[]` | unchanged |

Returning from a function is **backtracking**. It does not print or unmark that vertex.

## 5. Connect the explanation to the code

| Code | Plain-language meaning |
| --- | --- |
| `graph[u][v] == 1` | There is a door from u to v |
| `!visited[v]` | We have not discovered this room yet |
| `waiting[rear++] = v` | Add v at the back, then advance rear |
| `waiting[front++]` | Take the oldest waiting vertex, then advance front |
| `dfs(v, visited)` | Finish exploring v's branch before continuing here |

Visited marking prevents infinite repetition around cycles. Exploring each discovered vertex's outgoing edges eventually discovers every reachable vertex. BFS's first-in-first-out queue makes it process earlier distance levels first; DFS's recursive calls make it finish one branch first.

With the matrix representation, worst-case time is O(V²) for either traversal. The graph needs O(V²) space and the queue/recursion and visited state need O(V) extra space, within the program's fixed classroom limits.

**Teach it back:** Why does BFS mark on enqueue? So two different parents cannot queue the same room. Why reset visits for DFS? Otherwise rooms marked by BFS would appear already explored. In a disconnected graph, only the starting component is traversed; in a directed graph, only outgoing edges are followed.

## Run the main example yourself

From the repository root, compile and run:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_08_bfs_dfs.cpp -o build/experiment_08_bfs_dfs
./build/experiment_08_bfs_dfs < examples/experiment_08.in
```

Complete sample input:

```text
6 7
0
0 1
0 2
1 3
1 4
2 4
3 5
4 5
0
```

Expected output (trailing spaces are omitted):

```text
Adjacency Matrix:
0 1 1 0 0 0
1 0 0 1 1 0
1 0 0 0 1 0
0 1 0 0 0 1
0 1 1 0 0 1
0 0 0 1 1 0
Starting Vertex: 0
BFS Traversal:
0 1 2 3 4 5
DFS Traversal:
0 1 3 5 4 2
```

Before running, cover the final answer and predict each step on paper. Then explain one changed variable at a time using the walkthrough above.
