#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int weight, u, v;
};

class Graph {
private:
    int vertices;
    vector<vector<pair<int, int>>> adjList;

public:
    Graph(int v) {
        vertices = v;
        adjList.resize(v);
    }

    void addEdge(int u, int v, int weight) {
        adjList[u].push_back({v, weight});
        adjList[v].push_back({u, weight}); // For undirected graph
    }

    void displayAdjList() {
        cout << "Adjacency List:" << endl;
        for (int i = 0; i < vertices; i++) {
            cout << i << ": ";
            for (auto& p : adjList[i]) {
                cout << "(" << p.first << ", " << p.second << ") ";
            }
            cout << endl;
        }
    }

    // Union-Find structure
    vector<int> parent;
    vector<int> rank;

    void makeSet(int v) {
        parent[v] = v;
        rank[v] = 0;
    }

    int findSet(int v) {
        if (parent[v] != v) {
            parent[v] = findSet(parent[v]); // Path compression
        }
        return parent[v];
    }

    void unionSets(int u, int v) {
        int rootU = findSet(u);
        int rootV = findSet(v);
        if (rootU != rootV) {
            if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
        }
    }

    void kruskalMST() {
        parent.resize(vertices);
        rank.resize(vertices);
        for (int i = 0; i < vertices; i++) {
            makeSet(i);
        }

        // Collect all edges
        vector<Edge> edges;
        for (int u = 0; u < vertices; u++) {
            for (auto& p : adjList[u]) {
                int v = p.first;
                int weight = p.second;
                if (u < v) { // To avoid duplicates
                    edges.push_back({weight, u, v});
                }
            }
        }

        // Sort edges by weight
        sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
            return a.weight < b.weight;
        });

        // Kruskal's algorithm
        vector<Edge> mst;
        int totalWeight = 0;
        for (auto& edge : edges) {
            int weight = edge.weight, u = edge.u, v = edge.v;
            if (findSet(u) != findSet(v)) {
                unionSets(u, v);
                mst.push_back({weight, u, v});
                totalWeight += weight;
            }
        }

        // Display MST
        cout << "Minimum Spanning Tree:" << endl;
        for (auto& edge : mst) {
            cout << edge.u << " - " << edge.v << " : " << edge.weight << endl;
        }
        cout << "Total weight: " << totalWeight << endl;
    }
};

int main() {
    int vertices, edges;
    cout << "Enter number of vertices: ";
    cin >> vertices;
    cout << "Enter number of edges: ";
    cin >> edges;

    Graph g(vertices);

    cout << "Enter edges (u v weight):" << endl;
    for (int i = 0; i < edges; i++) {
        int u, v, weight;
        cin >> u >> v >> weight;
        g.addEdge(u, v, weight);
    }

    g.displayAdjList();

    g.kruskalMST();

    return 0;
}
