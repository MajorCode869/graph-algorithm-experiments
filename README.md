# Graph Algorithm Experiments — Simple C++

Six standalone programs for experiments 8–13. Each program uses small functions, ordinary loops, fixed-size arrays, and comments explaining the important decisions. No external C++ libraries are needed.

The programs follow the supplied experiment handouts. Read [Explain it simply](docs/explain_it_simply.md) for everyday analogies, hand-worked examples, why each algorithm works, complexity, and questions to practice teaching someone else.

## Programs

| Experiment | Program | Purpose |
| --- | --- | --- |
| 8 | [BFS and DFS](src/experiment_08_bfs_dfs.cpp) | Represent a graph as a matrix and traverse it from a start vertex |
| 9 | [Prim](src/experiment_09_prims.cpp) | Grow a minimum spanning tree from a starting vertex |
| 10 | [Kruskal](src/experiment_10_kruskals.cpp) | Build an MST with disjoint sets, path compression, and union by rank |
| 11 | [Euler detection](src/experiment_11_euler.cpp) | Check degrees and connectivity to detect a path or circuit |
| 12 | [Bellman–Ford](src/experiment_12_bellman_ford.cpp) | Find source-based shortest distances and detect reachable negative cycles |
| 13 | [Floyd–Warshall](src/experiment_13_floyd_warshall.cpp) | Find all-pairs shortest distances and detect negative cycles |

## End-to-end algorithm walkthroughs

Each walkthrough starts with the problem and sample input, explains the algorithm in plain language, traces the changing state through every stage, and finishes with the expected output and run command.

- **Experiment 8: [BFS and DFS](docs/walkthroughs/08_bfs_dfs.md)**
- **Experiment 9: [Prim's algorithm](docs/walkthroughs/09_prims.md)**
- **Experiment 10: [Kruskal's algorithm](docs/walkthroughs/10_kruskals.md)** — a visual trace with two cycle rejections before the MST completes; run `examples/experiment_10_cycles.in`.
- **Experiment 11: [Euler path and circuit detection](docs/walkthroughs/11_euler.md)**
- **Experiment 12: [Bellman–Ford](docs/walkthroughs/12_bellman_ford.md)**
- **Experiment 13: [Floyd–Warshall](docs/walkthroughs/13_floyd_warshall.md)**

Use the [short explanation guide](docs/explain_it_simply.md) for a quick review, then work through these examples on paper and teach the steps aloud.

## Flowcharts and postgraduate MCQs

- [Hand-drawable flowcharts](docs/flowcharts/README.md): nine diagrams covering all seven algorithms, drawing instructions, sample traces, editable Mermaid sources, and downloadable SVG diagrams.
- [36 postgraduate-level MCQs](docs/mcq/questions.md): six questions per experiment on invariants, correctness, traces, counterexamples, complexity, and algorithm adaptations.
- [Answer key with explanations](docs/mcq/answers.md): the correct option and reasoning about the distractors for every question.

Use the worked example first, redraw the flowchart from memory, and then attempt the questions before reading the answers.

## Compile and run one program

Use a compiler supporting C++17, such as GCC or Clang. From this repository's folder:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic src/experiment_08_bfs_dfs.cpp -o build/experiment_08_bfs_dfs
./build/experiment_08_bfs_dfs < examples/experiment_08.in
```

Replace the source, executable, and input names to run another experiment. In an IDE, open and run one `.cpp` file at a time: each file has its own `main()`.

If Make is installed, build and run all six like this:

```sh
make
./build/experiment_08_bfs_dfs < examples/experiment_08.in
./build/experiment_09_prims < examples/experiment_09.in
./build/experiment_10_kruskals < examples/experiment_10.in
./build/experiment_11_euler < examples/experiment_11.in
./build/experiment_12_bellman_ford < examples/experiment_12.in
./build/experiment_13_floyd_warshall < examples/experiment_13.in
```

Each `.in` file has a corresponding `.out` file containing the expected result. Programs deliberately omit input prompts so the output is easy to compare. To type input yourself, run without `< examples/...` and enter the values in the order below; whitespace separates values.

## Input formats

Vertices are numbered **0 to V−1**. Enter integer weights. Limits are **1–100 vertices**, **0–10,000 edge records**, and weights between **−1,000,000 and 1,000,000**. Euler detection additionally requires a simple graph, so E cannot exceed V(V−1)/2. These classroom limits keep arrays and arithmetic easy to understand. Invalid input prints an error and exits with status 1.

| Experiment | Input in order |
| --- | --- |
| 8 | `V E`; graph type (`0` undirected, `1` directed); E pairs `u v`; starting vertex |
| 9 | `V`; V rows of V weights; starting vertex |
| 10 | `V E`; E triples `u v weight`, one record per undirected edge |
| 11 | `V E`; E pairs `u v`, one record per undirected edge |
| 12 | `V E`; E triples `u v weight`, one record per directed edge; source vertex |
| 13 | `V`; V rows of V weights |

For matrices, enter uppercase `INF` for a missing edge and `0` on the diagonal. Prim's matrix must be symmetric. A zero off the diagonal is a genuine zero-cost edge. Floyd–Warshall also accepts `999` for a missing edge to match its handout; consequently 999 is reserved as an input sentinel in that program. Internally, missing distances use a much larger value, so valid path totals of 999 or greater still work.

BFS/DFS explore only vertices reachable from the start and try neighbors in increasing vertex order. Duplicate BFS/DFS edge records simply mark the same matrix cell again. Euler detection rejects self-loops and repeated edges, ignores isolated vertices when checking connectivity, and reports both path and circuit for a graph with no edges. It does not print an actual Euler walk.

Prim and Kruskal accept zero and negative weights. Disconnected graphs report that no spanning tree exists instead of labeling a partial result as an MST. Kruskal can process parallel edges; self-loops are skipped naturally because their endpoints have the same representative.

Bellman–Ford reports only negative cycles reachable from its source. Its predecessor column is the previous vertex on the recorded path; −1 means no predecessor. Floyd–Warshall checks for a negative cycle after every intermediate-vertex stage and stops when one is found. It suppresses the distance matrix in that case because affected pairs have no finite shortest distance. It does not classify individual affected pairs.

## How to study and explain the code

1. Read the analogy for an experiment in [the explanation guide](docs/explain_it_simply.md).
2. Draw its sample graph and predict the result before running it.
3. Find the main algorithm function. Explain each array in one sentence.
4. Trace one loop iteration by hand, writing down which values change and why.
5. Close the code and teach the idea aloud. If you cannot explain a step, return to that step and try a smaller graph.

Useful C++ details: `{}` initializes an array to zeros; `bool` stores true/false; `long long` holds larger integer costs; `&` passes a variable by reference so a function can fill it; and a recursive function calls itself to finish a smaller part of the job. A few global arrays keep matrix passing simple in these small, independent lab programs.

## Verify the programs

```sh
make test
```

Only the optional test runner needs Python 3, using its standard library. The experiment code itself is entirely C++. Tests compare sample outputs and exercise disconnected graphs, directed traversal, zero/negative weights, isolated vertices, negative cycles, and invalid input. Compiler warnings are enabled by default.

## Notes about the supplied material

The explanation guide corrects two worked-example mistakes: Kruskal's rank updates and Bellman–Ford's intermediate pass table. The final example MST costs and shortest distances agree with the handouts. The original PDFs are not needed to compile or run this repository.
