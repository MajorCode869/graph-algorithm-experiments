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

The input sets `vertices = 6`, `edges = 7`, `directed = 0`, and `start = 0`.

`graph` begins with all zeros. For edge `0 1`, set both `graph[0][1]` and `graph[1][0]` to 1. Repeat for every edge. Here is `graph[u][v]` for rows and columns 0–5; the rest of the 100×100 array remains zero:

```text
         v = 0 1 2 3 4 5
u = 0        0 1 1 0 0 0
u = 1        1 0 0 1 1 0
u = 2        1 0 0 0 1 0
u = 3        0 1 0 0 0 1
u = 4        0 1 1 0 0 1
u = 5        0 0 0 1 1 0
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

These are the **actual variable names and stored values** from `bfs(start)`. Arrays show indexes **0–5 in order**. Their capacity is 100: unused `visited[6..99]` entries stay `false`; `waiting[6..99]` is never written or read in this example.

- `?` means a `waiting` slot has **not been initialized**. It is not zero; the code must not read it yet.
- `—` means `u` has not been declared yet.
- A “finish row” snapshot is taken just after the neighbor loop, while that iteration's `u` still exists. The loop variable `v` is out of scope at that point; its scan is shown separately below.

| Checkpoint | `u` | `waiting[0..5]` | `front` | `rear` | `visited[0..5]` |
| --- | ---: | --- | ---: | ---: | --- |
| Before marking `start` | — | `[?,?,?,?,?,?]` | 0 | 0 | `[false,false,false,false,false,false]` |
| Mark and enqueue `start = 0` | — | `[0,?,?,?,?,?]` | 0 | 1 | `[true,false,false,false,false,false]` |
| Finish row `graph[0]` | 0 | `[0,1,2,?,?,?]` | 1 | 3 | `[true,true,true,false,false,false]` |
| Finish row `graph[1]` | 1 | `[0,1,2,3,4,?]` | 2 | 5 | `[true,true,true,true,true,false]` |
| Finish row `graph[2]` | 2 | `[0,1,2,3,4,?]` | 3 | 5 | `[true,true,true,true,true,false]` |
| Finish row `graph[3]` | 3 | `[0,1,2,3,4,5]` | 4 | 6 | `[true,true,true,true,true,true]` |
| Finish row `graph[4]` | 4 | `[0,1,2,3,4,5]` | 5 | 6 | `[true,true,true,true,true,true]` |
| Finish row `graph[5]` | 5 | `[0,1,2,3,4,5]` | 6 | 6 | `[true,true,true,true,true,true]` |

**Why doesn't `waiting` shrink?** Removing an item only increases `front`. After processing vertex 1, the stored array is `[0,1,2,3,4,?]`, but only indexes `front=2` through `rear-1=4` are pending: values 2,3,4. There is no separate “queue remaining” array in the code.

At the end, `front == rear == 6`, so the queue is empty **even though `waiting` still contains `[0,1,2,3,4,5]`**.

#### Inside the first row: the exact `u` and `v` checks

`int u = waiting[front++]` reads `waiting[0] = 0`, then sets `front = 1`. At this moment `rear = 1`, `waiting = [0,?,?,?,?,?]`, and `visited = [true,false,false,false,false,false]` for indexes 0–5.

Hold `u = 0` fixed while v scans its row. The `visited[v]` column shows its stored value before that iteration; C++ evaluates `!visited[v]` only when an edge exists.

| `v` | `graph[0][v]` | `visited[v]` before | Action |
| ---: | ---: | --- | --- |
| 0 | 0 | `true` | No edge: skip. |
| 1 | 1 | `false` | Set `visited[1]=true`, write `waiting[1]=1`, increase `rear` to 2. |
| 2 | 1 | `false` | Set `visited[2]=true`, write `waiting[2]=2`, increase `rear` to 3. |
| 3 | 0 | `false` | No edge: skip. |
| 4 | 0 | `false` | No edge: skip. |
| 5 | 0 | `false` | No edge: skip. |
| 6 | Not accessed | Not accessed | `v < vertices` is `6 < 6`, false: leave the loop. |

This produces the first “finish row” snapshot above. Later, when `u=2, v=4`, `graph[2][4]=1` but `visited[4]=true`, so vertex 4 is not enqueued again.

Each removed `u` is printed before scanning its row. The BFS output is **`0 1 2 3 4 5`**.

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

After BFS returns, `main()` creates a **separate** all-false array named `visited` and calls `dfs(start, visited)`. DFS's recursive calls share this array; each call has its own `u` and `v`. As above, only indexes 0–5 are shown; `visited[6..99]` stays `false`.

“Active calls” below lists the `u` values in the runtime call stack, oldest first. It is an explanation of recursion, **not a `stack` array in the C++ code**. The rightmost call is currently running.

- On entry, the snapshot follows marking and printing u, before the `for` loop declares v: `v` is shown as `—`.
- On resuming a caller, the snapshot is immediately after its `dfs(v, visited)` returns, **before `v++`**. Its v still names the child that just returned.

| Checkpoint | Active `u` | Active `v` | `visited[0..5]` | Active calls (`u` values) |
| --- | ---: | ---: | --- | --- |
| Fresh array in `main()` | — | — | `[false,false,false,false,false,false]` | `[]` |
| Enter `dfs(0)`; mark and print 0 | 0 | — | `[true,false,false,false,false,false]` | `[0]` |
| Enter `dfs(1)` from 0 | 1 | — | `[true,true,false,false,false,false]` | `[0,1]` |
| Enter `dfs(3)` from 1 | 3 | — | `[true,true,false,true,false,false]` | `[0,1,3]` |
| Enter `dfs(5)` from 3 | 5 | — | `[true,true,false,true,false,true]` | `[0,1,3,5]` |
| Enter `dfs(4)` from 5 | 4 | — | `[true,true,false,true,true,true]` | `[0,1,3,5,4]` |
| Enter `dfs(2)` from 4 | 2 | — | `[true,true,true,true,true,true]` | `[0,1,3,5,4,2]` |
| Return from 2; resume 4 | 4 | 2 | `[true,true,true,true,true,true]` | `[0,1,3,5,4]` |
| Return from 4; resume 5 | 5 | 4 | `[true,true,true,true,true,true]` | `[0,1,3,5]` |
| Return from 5; resume 3 | 3 | 5 | `[true,true,true,true,true,true]` | `[0,1,3]` |
| Return from 3; resume 1 | 1 | 3 | `[true,true,true,true,true,true]` | `[0,1]` |
| Return from 1; resume 0 | 0 | 1 | `[true,true,true,true,true,true]` | `[0]` |
| Return from 0 to `main()` | — | — | `[true,true,true,true,true,true]` | `[]` |

For example, in `dfs(4)`, v=0 has no edge, v=1 is already visited, and v=2 is an unvisited neighbor. The call `dfs(2, visited)` pauses `dfs(4)` with **`u=4, v=2`**. When it returns, that caller resumes with the same values, then advances v to 3. Its remaining neighbors introduce no new calls.

Returning from a function is **backtracking**. It does not clear any `visited` entry or print a vertex again. The DFS output, printed on entry to each call, is **`0 1 3 5 4 2`**.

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
