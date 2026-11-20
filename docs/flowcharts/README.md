# Flowcharts you can draw and explain

[Repository guide](../../README.md) · [Worked examples](../explain_it_simply.md#complete-worked-examples) · [Postgraduate MCQs](../mcq/questions.md)

These nine small diagrams cover the seven algorithms (BFS and DFS separately), with two extra detail diagrams for shortest-path updates. Each follows the current C++ code. Use the main diagram on a board, then draw a detail diagram only when explaining that operation.

## Drawing conventions

| Shape | Meaning | What to write inside |
| --- | --- | --- |
| Oval / rounded terminal | Begin, finish, or return | `Start`, `Return`, or `Continue with next edge` |
| Rectangle | Change state or perform a calculation | `Mark v; enqueue v` |
| Diamond | Ask a question | `Queue has items?` |
| Parallelogram | Input/output, sometimes grouped with its immediate update | `Print distances` |
| Rectangle with double side lines | Call or expanded subprocedure | `Call dfs(v, visited)` |
| Arrow | Control proceeds to the next operation | Label decision branches Yes/No |

Draw from top to bottom. Put the normal continuation down the center, the other decision branch to one side, and loop-back arrows around the outside. Colors are unnecessary. The drawing-order lists below tell you which blocks to place first; loops can revisit them many times.

**Scope:** These charts start at the algorithm function after `main()` has read and validated the graph. To draw the whole program, prepend `Start → Read input → Input valid?`; send No to `Print error → Stop`, and Yes to the relevant chart. Input formats and validation rules are in the [README](../../README.md#input-formats). V means the number of vertices and E the number of edge records. INF means unreachable or no edge.

A compact box such as “scan every edge” includes the complete stated loop. It is not one arbitrarily chosen edge. Detail charts expand those boxes. Arrows describe control flow; they do not represent edges of the input graph.

## Index

- [BFS](#bfs)
- [DFS](#dfs)
- [Prim](#prim)
- [Kruskal](#kruskal)
- [Euler detection](#euler-detection)
- [Bellman-Ford](#bellman-ford)
- [Floyd-Warshall](#floyd-warshall)

## BFS

[C++ source](../../src/experiment_08_bfs_dfs.cpp) · [Worked example](../walkthroughs/08_bfs_dfs.md) · [Editable Mermaid source](08_bfs.mmd) · [SVG to download or print](rendered/08_bfs.svg)

```mermaid
flowchart TB
    A(["Start bfs(start)"]) --> B["Clear visited; front = rear = 0"]
    B --> C["Mark start; enqueue start"]
    C --> D{"front less than rear?"}
    D -->|"No"| Z(["Return"])
    D -->|"Yes"| E[/"Dequeue u; print u"/]
    E --> F["v = 0"]
    F --> G{"v less than V?"}
    G -->|"No"| D
    G -->|"Yes"| H{"Edge u to v exists<br/>and v is unvisited?"}
    H -->|"Yes"| I["Mark v; enqueue v"]
    H -->|"No"| J["v = v + 1"]
    I --> J
    J --> G
```

### Draw and explain

1. Place initialization, marking/enqueuing the start, and the queue-nonempty diamond.
2. Below Yes, place dequeue/print and the neighbor loop starting at v = 0.
3. Add the edge-and-unvisited diamond. Its Yes branch marks/enqueues v; both branches then increment v.
4. Route the neighbor loop back to its test; route “no more neighbors” back to the queue test. An empty queue returns.

**Say aloud:** “Take the oldest waiting room, discover its unvisited neighbors, and repeat.” Mark a vertex when adding it to the queue, not when removing it. `front` is the next removal index; `rear` is the next insertion index.

**Trace beside the diagram:** For the repository sample, the queue after each removal is `[1,2]`, `[2,3,4]`, `[3,4]`, `[4,5]`, `[5]`, `[]`. Output is `0 1 2 3 4 5`.

## DFS

[C++ source](../../src/experiment_08_bfs_dfs.cpp) · [Worked example](../walkthroughs/08_bfs_dfs.md) · [Editable Mermaid source](08_dfs.mmd) · [SVG to download or print](rendered/08_dfs.svg)

```mermaid
flowchart TB
    A(["Enter dfs(u, visited)"]) --> B[/"Mark u visited; print u"/]
    B --> C["v = 0"]
    C --> D{"v less than V?"}
    D -->|"No"| Z(["Return to caller"])
    D -->|"Yes"| E{"Edge u to v exists<br/>and v is unvisited?"}
    E -->|"Yes"| F[["Call dfs(v, visited)<br/>Wait until it returns"]]
    E -->|"No"| G["v = v + 1"]
    F --> G
    G --> D
```

### Draw and explain

1. Draw entry, mark/print, and the neighbor-index initialization.
2. Draw the “more neighbors?” diamond, followed by the edge-and-unvisited diamond.
3. On Yes, use a subprocedure box for the recursive call. Both branches continue to increment the caller's v.
4. Loop to the neighbor test. When it is false, return to the calling function.

**Say aloud:** “Visit this room, finish an unexplored neighbor's entire branch, then continue where I paused.” Each recursive call has its own u and v, but all calls share visited. Return does not clear visited.

**Trace beside the diagram:** Calls descend `0 → 1 → 3 → 5 → 4 → 2`, then return `2 → 4 → 5 → 3 → 1 → 0 → main`. Print only on entry, so the traversal is `0 1 3 5 4 2`.

**Experiment 8's caller:** `main()` displays the matrix, calls BFS, creates a fresh DFS visited array, and calls `dfs(start, visited)`. Do not join the DFS return arrow back to its own entry: it returns to the paused caller. The Euler program uses a similar connectivity DFS without printing vertices.

## Prim

[C++ source](../../src/experiment_09_prims.cpp) · [Worked example](../walkthroughs/09_prims.md) · [Editable Mermaid source](09_prims.mmd) · [SVG to download or print](rendered/09_prims.svg)

```mermaid
flowchart TB
    A(["Start prim(V, start)"]) --> B["All keys = INF; parents = -1<br/>All in_mst = false; key[start] = 0"]
    B --> C["step = 0"]
    C --> D{"step less than V?"}
    D -->|"No"| O[/"Print parent edges except start<br/>Print total cost"/]
    O --> Z(["Return"])
    D -->|"Yes"| E[["u = find_min_key(key, in_mst, V)"]]
    E --> F{"u equals -1?"}
    F -->|"Yes"| X[/"Report disconnected graph"/]
    X --> Z
    F -->|"No"| G["Set in_mst[u] = true"]
    G --> H["Scan all v outside the tree<br/>If graph[u][v] is less than key[v]:<br/>key[v] = graph[u][v]; parent[v] = u"]
    H --> I["step = step + 1"]
    I --> D
```

### Draw and explain

1. Draw array initialization and a loop controlled by step < V.
2. Inside the loop, draw `find_min_key` followed by the “u equals −1?” decision.
3. Put the disconnected output on the Yes side. On No, mark u in the tree and scan neighbors.
4. Increment step and loop. After V vertices, print parent edges and sum their weights.

**Expand the scan box if needed:** For each v, ask `outside tree AND graph[u][v] < key[v]?`. On Yes, replace key and parent; on either branch, try the next v. An INF edge cannot improve a key initially equal to INF.

**Say aloud:** “Add the cheapest available connection to our existing network.” The key is one edge's price, not a full source-to-vertex distance.

**Trace beside the diagram:** Select vertices `0,1,2,4,3`; selected-edge costs accumulate as `0,2,5,10,16`. The program calculates its actual total during the final printing loop.

## Kruskal

[C++ source](../../src/experiment_10_kruskals.cpp) · [Worked example](../walkthroughs/10_kruskals.md) · [Editable Mermaid source](10_kruskals.mmd) · [SVG to download or print](rendered/10_kruskals.svg)

```mermaid
flowchart TB
    A(["Start kruskal(V, E)"]) --> B["Sort edges by ascending weight<br/>Call make_set(v) for every vertex"]
    B --> C["i = 0; count = 0; total = 0"]
    C --> D{"i less than E<br/>and count less than V - 1?"}
    D -->|"Yes"| E["Read sorted edge u, v, w"]
    E --> F{"find(u) differs from find(v)?"}
    F -->|"Yes"| G["Select edge; count = count + 1<br/>total = total + w; unite(u, v)"]
    F -->|"No: would create cycle"| H["i = i + 1"]
    G --> H
    H --> D
    D -->|"No"| I{"count equals V - 1?"}
    I -->|"Yes"| O[/"Print selected edges and total"/]
    I -->|"No"| X[/"Report disconnected graph"/]
    O --> Z(["Return"])
    X --> Z
```

### Draw and explain

1. Draw sort, set initialization, and the edge-count/selected-count loop test.
2. Draw reading the next sorted edge and the “different representatives?” diamond.
3. On Yes, select the edge, increase count/cost, and unite. On No, skip the edge. Both branches advance i.
4. On loop exit, check count == V−1 before printing an MST; otherwise print disconnected.

**Explain the helpers:** `find(v)` follows parents to a root and compresses that path. `unite` attaches a lower-rank root below a higher-rank root; equal ranks cause the chosen new root's rank to increase by one. These parent links describe groups, not necessarily graph edges.

**Trace beside the diagram:** Use the [main rejection walkthrough](../walkthroughs/10_kruskals.md): accept 0–1 (1), accept 1–2 (2), **reject 0–2 (3)**, accept 1–3 (4), **reject 2–3 (5)**, accept 3–4 (6). The No branch is taken twice before the tree is complete. The accepted count progresses `1,2,2,3,3,4` and the total progresses `1,3,3,7,7,13`. Edge 2–4 (7) is not examined after the loop stops. The original handout sample is a separate input with cost 16.

## Euler detection

[C++ source](../../src/experiment_11_euler.cpp) · [Worked example](../walkthroughs/11_euler.md) · [Editable Mermaid source](11_euler.mmd) · [SVG to download or print](rendered/11_euler.svg)

```mermaid
flowchart TB
    A(["Start detect_euler()"]) --> B[/"Sum each matrix row into degree<br/>Print degrees; count odd degrees"/]
    B --> C["Find first vertex with positive degree"]
    C --> D{"Such a vertex exists?"}
    D -->|"No: empty trail"| BOTH[/"Euler circuit and path exist"/]
    D -->|"Yes"| E[["Clear visited<br/>Call connectivity DFS from that vertex"]]
    E --> F{"Every positive-degree<br/>vertex visited?"}
    F -->|"No"| NONE[/"Neither exists"/]
    F -->|"Yes"| G{"odd_count equals 0?"}
    G -->|"Yes"| BOTH
    G -->|"No"| H{"odd_count equals 2?"}
    H -->|"Yes"| PATH[/"Path exists; circuit does not"/]
    H -->|"No"| NONE
    BOTH --> Z(["Return"])
    PATH --> Z
    NONE --> Z
```

### Draw and explain

1. Draw degree calculation/output and choosing a positive-degree starting vertex.
2. Add the empty-graph branch directly to the “both exist” output.
3. For a nonempty graph, draw connectivity DFS and the all-positive-degree-vertices-visited decision.
4. Only after connectivity succeeds, test odd_count == 0 and then odd_count == 2. Connect the three outcomes to Return.

**Say aloud:** “Every intermediate junction needs an entrance and an exit. That pairs its edges. First make sure all the streets belong to one connected piece.” Isolated vertices are ignored, but disconnected components containing edges are not.

**Trace beside the diagram:** Square: degrees `[2,2,2,2]` → connected → both. Chain: `[1,2,2,1]` → connected → path only. Star: `[3,1,1,1]` → connected → neither. Two separate triangles: all even, but disconnected → neither.

The chart expands `connected()` inline for teaching. The implementation returns a boolean to `detect_euler()`, which then makes the degree-based decision. This is existence detection, not construction of an Euler walk.

## Bellman-Ford

[C++ source](../../src/experiment_12_bellman_ford.cpp) · [Worked example](../walkthroughs/12_bellman_ford.md) · [Editable Mermaid source](12_bellman_ford.mmd) · [SVG to download or print](rendered/12_bellman_ford.svg)

```mermaid
flowchart TB
    A(["Start bellman_ford(V, E, source)"]) --> B["All distances = INF; predecessors = -1<br/>distance[source] = 0; pass = 1"]
    B --> C{"pass less than V?"}
    C -->|"Yes"| D[["Scan every edge in input order<br/>Apply relaxation detail to each edge"]]
    D --> E["pass = pass + 1"]
    E --> C
    C -->|"No"| F[["Scan edges once more without updates<br/>Check for any reachable improvement"]]
    F --> G{"Any reachable edge<br/>can improve a distance?"}
    G -->|"Yes"| X[/"Report reachable negative cycle"/]
    G -->|"No"| O[/"Print distances and predecessors<br/>Report no reachable negative cycle"/]
    X --> Z(["Return"])
    O --> Z
```

### Draw and explain

1. Draw initialization and the pass < V diamond, with pass initially 1.
2. Place the complete edge scan inside that loop, then increment pass.
3. After V−1 passes, draw a separate read-only edge scan and an improvement-exists diamond.
4. Split into a reachable-negative-cycle warning or the final distance/predecessor output.

**Say aloud:** “Try every road to improve route prices. After enough passes, a further reachable improvement proves a negative cycle.” Updates within a pass take effect immediately; preserve input edge order.

**Trace beside the diagram:** Distance arrays after passes 1–4 are `[0,6,4,7,2]`, `[0,2,4,7,2]`, `[0,2,4,7,-2]`, `[0,2,4,7,-2]`. The additional check finds no improvement.

### Detail: relax one edge

[Editable source](12_relaxation.mmd) · [SVG to download or print](rendered/12_relaxation.svg). Use this inside the main pass loop.

```mermaid
flowchart TB
    A(["Consider edge u to v of weight w"]) --> B{"distance[u] is finite?"}
    B -->|"No"| Z(["Continue with next edge"])
    B -->|"Yes"| C["candidate = distance[u] + w"]
    C --> D{"candidate less than distance[v]?"}
    D -->|"No"| Z
    D -->|"Yes"| E["distance[v] = candidate<br/>predecessor[v] = u"]
    E --> Z
```

For the final read-only cycle check, use the same two decisions but **replace the update box with “report reachable negative cycle and return.”** If no edge qualifies after the entire scan, print distances. Do not modify distances in this last check.

## Floyd-Warshall

[C++ source](../../src/experiment_13_floyd_warshall.cpp) · [Worked example](../walkthroughs/13_floyd_warshall.md) · [Editable Mermaid source](13_floyd_warshall.mmd) · [SVG to download or print](rendered/13_floyd_warshall.svg)

```mermaid
flowchart TB
    A(["Start floyd_warshall(V)<br/>distance_table already contains input"]) --> B["k = 0"]
    B --> C{"k less than V?"}
    C -->|"No"| O[/"Print distance matrix<br/>Report no negative cycle"/]
    O --> Z(["Return"])
    C -->|"Yes"| D[["For i = 0 to V - 1<br/>For j = 0 to V - 1<br/>Apply pair-update detail"]]
    D --> E{"Any negative diagonal entry?"}
    E -->|"Yes"| X[/"Report negative cycle<br/>Do not print distance matrix"/]
    X --> Z
    E -->|"No"| F["k = k + 1"]
    F --> C
```

### Draw and explain

1. Draw k = 0 and the k < V diamond.
2. Inside the loop, draw the complete nested i,j scan using the fixed k.
3. After that scan, test the diagonal for a negative entry. A negative entry exits with a warning.
4. Otherwise increment k and loop. When all stages finish, print the matrix.

**Say aloud:** “Allow one more stopover city, then ask every pair whether going through it is cheaper.” k is the outer loop; i is the start, and j the destination. A stage uses previously improved subpaths, not just original edges.

**Trace beside the diagram:** k=0: no changes. k=1: 0→2 becomes 8, 3→2 becomes 1. k=2: 0→3 becomes 9, 1→3 becomes 4. k=3: 2→1 becomes −1. All diagonal entries remain zero.

The negative-cycle test occurs after each completed k stage in this implementation, rather than only after every stage has finished. It suppresses the whole output matrix on a cycle warning; it does not classify affected pairs individually.

### Detail: update one pair through k

[Editable source](13_pair_update.mmd) · [SVG to download or print](rendered/13_pair_update.svg). Use this for every i,j pair at the current k.

```mermaid
flowchart TB
    A(["Consider pair i, j at fixed k"]) --> B{"Both distance_table[i][k]<br/>and distance_table[k][j] finite?"}
    B -->|"No"| Z(["Continue with next pair"])
    B -->|"Yes"| C["through_k = distance_table[i][k]<br/>+ distance_table[k][j]"]
    C --> D{"through_k less than<br/>distance_table[i][j]?"}
    D -->|"Yes"| E["distance_table[i][j] = through_k"]
    D -->|"No"| Z
    E --> Z
```

Draw both reachability checks before the addition. The “continue” terminal returns to the i,j scan; it does not increment k by itself.

## Check your drawing before explaining it

- Every decision has labeled outcomes, and each path either continues, loops, or returns.
- Each loop returns to its own condition after the appropriate increment.
- A recursive DFS return resumes its caller; it does not restart the whole traversal.
- Disconnected-MST and negative-cycle branches cannot fall through to a success result.
- Trace the normal sample once, then an exceptional example from the walkthrough.

Copy any `.mmd` file to a Mermaid-compatible editor, or read the rendered diagrams directly in this Markdown file on GitHub. The separate sources exactly match the embedded diagrams.

The nine Mermaid sources were parsed, rendered locally, and visually checked. The SVG copies are self-contained vector images that stay sharp when enlarged; open one to print or insert it into presentation notes. GitHub may lay out its Mermaid rendering slightly differently.
