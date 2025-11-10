#include <iostream>
#include <vector>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

struct Edge {
    int src, dest, weight;
};

int minKey(int key[], bool mstSet[], int V) {
    int minVal = INT_MAX, min_index = -1;
    for (int v = 0; v < V; v++) {
        if (!mstSet[v] && key[v] < minVal) {
            minVal = key[v];
            min_index = v;
        }
    }
    return min_index;
}

int primMST(int **graph, int V, bool print = true) {
    int *parent = new int[V];
    int *key = new int[V];
    bool *mstSet = new bool[V];

    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        mstSet[i] = false;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < V - 1; count++) {
        int u = minKey(key, mstSet, V);
        if (u == -1) break;
        mstSet[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int totalWeight = 0;
    if (print) {
        cout << "\nEdges in MST:\n";
        for (int i = 1; i < V; i++) {
            cout << "  " << parent[i] << " - " << i << " : " << graph[i][parent[i]] << endl;
            totalWeight += graph[i][parent[i]];
        }
        cout << "Total cost of MST = " << totalWeight << endl;
    } else {
        for (int i = 1; i < V; i++)
            totalWeight += graph[i][parent[i]];
    }

    delete[] parent;
    delete[] key;
    delete[] mstSet;

    return totalWeight;
}

int** buildAdjMatrix(const vector<Edge> &edges, int V) {
    int **graph = new int*[V];
    for (int i = 0; i < V; i++) {
        graph[i] = new int[V];
        for (int j = 0; j < V; j++)
            graph[i][j] = 0;
    }

    for (auto &e : edges) {
        graph[e.src][e.dest] = e.weight;
        graph[e.dest][e.src] = e.weight;
    }
    return graph;
}

double runExperiment(int V) {
    int **graph = new int*[V];
    for (int i = 0; i < V; i++) {
        graph[i] = new int[V];
        for (int j = 0; j < V; j++) {
            if (i == j) graph[i][j] = 0;
            else graph[i][j] = rand() % 100 + 1;
        }
    }

    clock_t start = clock();
    primMST(graph, V, false);
    clock_t end = clock();

    for (int i = 0; i < V; i++)
        delete[] graph[i];
    delete[] graph;

    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));

    cout << "=== PRIM'S ALGORITHM DEMONSTRATION ===\n";

    vector<Edge> edges_demo = {
        {0, 1, 4}, {0, 2, 4}, {1, 2, 2},
        {2, 3, 3}, {2, 5, 2}, {2, 4, 4},
        {3, 4, 3}, {5, 4, 3}, {1, 5, 6}
    };

    int V_demo = 6;
    cout << "Vertices: " << V_demo << ", Edges: " << edges_demo.size() << endl;
    cout << "Edges (u, v, w):\n";
    for (auto &e : edges_demo)
        cout << "  " << e.src << " - " << e.dest << " : " << e.weight << endl;

    int **graphDemo = buildAdjMatrix(edges_demo, V_demo);
    primMST(graphDemo, V_demo, true);

    for (int i = 0; i < V_demo; i++)
        delete[] graphDemo[i];
    delete[] graphDemo;

    cout << "\n=== TIME ANALYSIS (in milliseconds) ===\n";
    cout << "--------------------------------------------------------------------\n";
    cout << " Vertices |  Time1 (ms) |  Time2 (ms) |  Time3 (ms) |  Mean (ms)\n";
    cout << "--------------------------------------------------------------------\n";

    int vertexCounts[] = {100, 200, 500, 1000};
    int numSizes = 4;

    for (int i = 0; i < numSizes; ++i) {
        int V = vertexCounts[i];
        double t1 = runExperiment(V);
        double t2 = runExperiment(V);
        double t3 = runExperiment(V);
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(9) << V << " |"
             << setw(12) << fixed << setprecision(3) << t1 << " |"
             << setw(12) << fixed << setprecision(3) << t2 << " |"
             << setw(12) << fixed << setprecision(3) << t3 << " |"
             << setw(11) << fixed << setprecision(3) << mean << "\n";
    }

    cout << "--------------------------------------------------------------------\n";
    return 0;
}
