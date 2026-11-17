// Floyd-Warshall tries each vertex as a stopover between every pair of vertices.
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

const int MAX_VERTICES = 100;
const long long INF = 1LL << 60;
long long distance_table[MAX_VERTICES][MAX_VERTICES];

bool read_weight(long long &weight) {
    string token;
    if (!(cin >> token)) return false;
    // Accept the handout's 999 sentinel as well as the readable word INF.
    if (token == "INF" || token == "999") {
        weight = INF;
        return true;
    }
    istringstream number(token);
    char extra;
    return (number >> weight) && !(number >> extra) &&
           weight >= -1000000 && weight <= 1000000;
}

void floyd_warshall(int vertices) {
    // Keep k outermost: each stage allows one more intermediate vertex.
    for (int k = 0; k < vertices; k++) {
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                if (distance_table[i][k] != INF && distance_table[k][j] != INF) {
                    long long through_k = distance_table[i][k] + distance_table[k][j];
                    if (through_k < distance_table[i][j]) {
                        distance_table[i][j] = through_k;
                    }
                }
            }
        }
        // Stop as soon as a negative cycle is proved. Repeating it has no minimum cost.
        for (int v = 0; v < vertices; v++) {
            if (distance_table[v][v] < 0) {
                cout << "Negative-weight cycle exists.\n"
                     << "A finite shortest-distance matrix cannot be reported.\n";
                return;
            }
        }
    }
    cout << "All-Pairs Shortest-Path Distance Matrix:\n";
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (distance_table[i][j] == INF) cout << "INF";
            else cout << distance_table[i][j];
            cout << ' ';
        }
        cout << '\n';
    }
    cout << "No negative-weight cycle exists.\n";
}

int main() {
    int vertices;
    // Input: V, then a directed V-by-V weight matrix with zero diagonal.
    if (!(cin >> vertices) || vertices < 1 || vertices > MAX_VERTICES) {
        cerr << "Vertex count must be between 1 and 100.\n";
        return 1;
    }
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (!read_weight(distance_table[i][j]) || (i == j && distance_table[i][j] != 0)) {
                cerr << "Invalid matrix: use bounded integers, INF, and zero diagonal.\n";
                return 1;
            }
        }
    }
    floyd_warshall(vertices);
}
