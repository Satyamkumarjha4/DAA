#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <iomanip>
using namespace std;

struct Edge {
    int src, dest, weight;
};

struct DisjointSet {
    vector<int> parent, rank;
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i)
            parent[i] = i;
    }
    int find(int u) {
        if (u != parent[u])
            parent[u] = find(parent[u]);
        return parent[u];
    }
    void unite(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return;
        if (rank[u] < rank[v]) parent[u] = v;
        else if (rank[u] > rank[v]) parent[v] = u;
        else {
            parent[v] = u;
            rank[u]++;
        }
    }
};

vector<Edge> kruskalMST(vector<Edge>& edges, int V) {
    sort(edges.begin(), edges.end(), [](Edge a, Edge b) {
        return a.weight < b.weight;
    });

    DisjointSet ds(V);
    vector<Edge> mst;
    for (auto& edge : edges) {
        if (ds.find(edge.src) != ds.find(edge.dest)) {
            mst.push_back(edge);
            ds.unite(edge.src, edge.dest);
        }
        if (mst.size() == V - 1)
            break;
    }
    return mst;
}

double runExperiment(int V) {
    int E = V * 3;
    vector<Edge> edges(E);

    for (int i = 0; i < E; ++i) {
        edges[i].src = rand() % V;
        edges[i].dest = rand() % V;
        edges[i].weight = rand() % 100 + 1;
        if (edges[i].src == edges[i].dest)
            edges[i].dest = (edges[i].dest + 1) % V;
    }

    clock_t start = clock();
    vector<Edge> mst = kruskalMST(edges, V);
    clock_t end = clock();

    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));

    cout << "=== KRUSKAL'S ALGORITHM DEMONSTRATION ===\n";
    int V_demo = 6;
    vector<Edge> edges_demo = {
        {0, 1, 4}, {0, 2, 4}, {1, 2, 2}, {2, 3, 3},
        {2, 5, 2}, {2, 4, 4}, {3, 4, 3}, {5, 4, 3}, {1, 5, 6}
    };

    cout << "Vertices: " << V_demo << ", Edges: " << edges_demo.size() << endl;
    cout << "Edges (u, v, w):\n";
    for (auto& e : edges_demo)
        cout << "  " << e.src << " - " << e.dest << " : " << e.weight << endl;

    vector<Edge> mst_demo = kruskalMST(edges_demo, V_demo);
    int totalCost = 0;
    cout << "\nEdges in MST:\n";
    for (auto& e : mst_demo) {
        cout << "  " << e.src << " - " << e.dest << " : " << e.weight << endl;
        totalCost += e.weight;
    }
    cout << "Total cost of MST = " << totalCost << endl;

    cout << "\n=== TIME ANALYSIS (in milliseconds) ===\n";
    int vertexSizes[] = {100, 200, 500, 1000};
    int numSizes = 4;

    cout << "--------------------------------------------------------------------\n";
    cout << " Vertices |  Time1 (ms) |  Time2 (ms) |  Time3 (ms) |  Mean (ms)\n";
    cout << "--------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; ++i) {
        int V = vertexSizes[i];
        double t1 = runExperiment(V);
        double t2 = runExperiment(V);
        double t3 = runExperiment(V);
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(9) << V << " |"
             << setw(12) << fixed << setprecision(3) << t1 << " |"
             << setw(12) << fixed << setprecision(3) << t2 << " |"
             << setw(12) << fixed << setprecision(3) << t3 << " |"
             << setw(10) << fixed << setprecision(3) << mean << "\n";
    }

    cout << "--------------------------------------------------------------------\n";
    return 0;
}
