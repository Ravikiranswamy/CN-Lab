#include <iostream>
using namespace std;

#define INF 999999

void printSolution(int dist[], int n) {
    cout << "\nVertex\tDistance from Source\n";

    for (int i = 0; i < n; i++) {
        cout << i + 1 << "\t\t";

        if (dist[i] == INF)
            cout << "Infinity";
        else
            cout << dist[i];

        cout << endl;
    }
}

void bellmanFord(int n, int graph[100][100], int source) {
    int dist[100];

    for (int i = 0; i < n; i++)
        dist[i] = INF;

    dist[source] = 0;

    // Relax edges n-1 times
    for (int i = 0; i < n - 1; i++) {
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) {
                if (graph[u][v] != 0 && dist[u] != INF &&
                    dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }
    }

    printSolution(dist, n);
}

int main() {
    int n, graph[100][100], source;

    cout << "Enter the number of vertices: ";
    cin >> n;

    cout << "Enter the weight matrix of the graph (use 0 for no edge):\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    cout << "Enter the source vertex (1-based index): ";
    cin >> source;

    bellmanFord(n, graph, source - 1);

    return 0;
}
