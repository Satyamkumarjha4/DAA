#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

struct Edge {
    int to, weight;
};

vector<int> dijkstra(int V, vector<vector<Edge>>& adj, int src) {
    vector<int> dist(V, INT_MAX);
    dist[src] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u]) continue;

        for (auto edge : adj[u]) {
            int v = edge.to;
            int w = edge.weight;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

double runExperiment(int V) {
    vector<vector<Edge>> adj(V);
    int E = V * 4;

    for (int i = 0; i < E; ++i) {
        int u = rand() % V;
        int v = rand() % V;
        if (u == v) continue;
        int w = rand() % 100 + 1;
        adj[u].push_back({v, w});
    }

    int src = 0;
    clock_t start = clock();
    dijkstra(V, adj, src);
    clock_t end = clock();

    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));

    cout << "=== DIJKSTRA'S ALGORITHM DEMONSTRATION ===\n";
    int V_demo = 8;
    vector<vector<Edge>> adj(V_demo);

    for (int i = 0; i < V_demo * 2; ++i) {
        int u = rand() % V_demo;
        int v = rand() % V_demo;
        if (u == v) continue;
        int w = rand() % 20 + 1;
        adj[u].push_back({v, w});
    }

    cout << "\nAdjacency List (vertex -> (neighbour, weight)):\n";
    for (int i = 0; i < V_demo; ++i) {
        cout << i << " -> ";
        for (auto e : adj[i])
            cout << "(" << e.to << "," << e.weight << ") ";
        cout << endl;
    }

    int src = 0;
    cout << "\nSource vertex: " << src << endl;
    vector<int> dist = dijkstra(V_demo, adj, src);

    cout << "Shortest distances from source:\n";
    for (int i = 0; i < V_demo; ++i)
        cout << "  Vertex " << i << " : " << dist[i] << endl;

    cout << "\n=== TIME ANALYSIS (in milliseconds) ===\n";
    int vertexSizes[] = {100, 200, 500, 1000};
    int numSizes = 4;

    cout << "--------------------------------------------------------------------\n";
    cout << " Vertices |   Time1 (ms) |   Time2 (ms) |   Time3 (ms) |   Mean (ms)\n";
    cout << "--------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; ++i) {
        int V = vertexSizes[i];
        double t1 = runExperiment(V);
        double t2 = runExperiment(V);
        double t3 = runExperiment(V);
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(9) << V << " |"
             << setw(13) << fixed << setprecision(3) << t1 << " |"
             << setw(13) << fixed << setprecision(3) << t2 << " |"
             << setw(13) << fixed << setprecision(3) << t3 << " |"
             << setw(11) << fixed << setprecision(3) << mean << "\n";
    }

    cout << "--------------------------------------------------------------------\n";
    return 0;
}
