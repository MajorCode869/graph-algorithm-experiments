// Floyd-Warshall tries each vertex as a stopover between every pair of vertices.
// Worked examples: docs/walkthroughs/13_floyd_warshall.md
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// Fixed capacity; the loops use the actual number of input vertices.
const int MAX_VERTICES = 100;
// 2^60 as a long long: a large marker for "no known route", not a real cost.
const long long INF = 1LL << 60;
// Row i, column j stores the best known TOTAL cost from i to j.
// Signed long long supports negative weights and larger route-cost sums.
long long distance_table[MAX_VERTICES][MAX_VERTICES];

// bool reports success. & lets this helper fill the caller's matrix cell.
bool read_weight(long long &weight) {
    // Read text first because an entry may be a number or the word INF.
    string token;
    if (!(cin >> token)) return false;
    // Accept the handout's 999 sentinel as well as the readable word INF.
    if (token == "INF" || token == "999") {
        weight = INF;
        return true;
    }
    istringstream number(token); // Convert this token to an integer.
    // Reject leftover characters such as the "abc" in "12abc".
    char extra;
    return (number >> weight) && !(number >> extra) &&
           weight >= -1000000 && weight <= 1000000;
}

// void: this function updates the matrix and prints, rather than returning it.
void floyd_warshall(int vertices) {
    // k is the newly allowed stopover. Finish ALL i,j pairs before changing k.
    // Earlier stages provide routes that later stages can build upon.
    for (int k = 0; k < vertices; k++) {
        // i is the starting vertex (row); j is the destination (column).
        // IDs run from 0 to vertices-1, so each loop uses < vertices.
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                // Both parts i->k and k->j must exist before adding their costs.
                // INF is a marker: adding a negative weight to it invents a route.
                if (distance_table[i][k] != INF && distance_table[k][j] != INF) {
                    // These parts may already include earlier stopovers.
                    long long through_k = distance_table[i][k] + distance_table[k][j];
                    // Replace only with a cheaper route; equal costs stay unchanged.
                    if (through_k < distance_table[i][j]) {
                        distance_table[i][j] = through_k;
                    }
                }
            }
        }
        // After the whole k stage, check routes from each vertex back to itself.
        // A negative diagonal proves a negative cycle; repeating it lowers cost forever.
        for (int v = 0; v < vertices; v++) {
            if (distance_table[v][v] < 0) {
                cout << "Negative-weight cycle exists.\n"
                     << "A finite shortest-distance matrix cannot be reported.\n";
                // Stop before printing temporary values as final shortest costs.
                return;
            }
        }
    }
    cout << "All-Pairs Shortest-Path Distance Matrix:\n";
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            // Still INF means j is unreachable from i; do not print the large marker.
            if (distance_table[i][j] == INF) cout << "INF";
            else cout << distance_table[i][j];
            cout << ' ';
        }
        cout << '\n';
    }
    cout << "No negative-weight cycle exists.\n";
}

int main() {
    // A vertex count is a whole number; valid IDs will be 0..vertices-1.
    int vertices;
    // Input: V, then a directed V-by-V weight matrix with zero diagonal.
    if (!(cin >> vertices) || vertices < 1 || vertices > MAX_VERTICES) {
        cerr << "Vertex count must be between 1 and 100.\n";
        return 1;
    }
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            // Calling read_weight here fills this cell even though it is inside an if.
            // Reject failed reads or a nonzero diagonal: staying put starts at cost 0.
            if (!read_weight(distance_table[i][j]) || (i == j && distance_table[i][j] != 0)) {
                cerr << "Invalid matrix: use bounded integers, INF, and zero diagonal.\n";
                return 1;
            }
        }
    }
    // Every active matrix cell has now been filled and validated.
    floyd_warshall(vertices);
}
