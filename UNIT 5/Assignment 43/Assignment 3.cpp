#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v, weight;
};

class Graph {
private:
    int vertices;
    vector<vector<pair<int, int>>> adjList; // adjacency list: vector of vectors of pairs (vertex, weight)

public:
    Graph(int v) {
        vertices = v;
        adjList.resize(v);
    }

    void addEdge(int u, int v, int weight) {
        adjList[u].push_back({v, weight});
        adjList[v].push_back({u, weight}); // undirected graph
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

    // Union-Find structure for Kruskal's algorithm
    vector<int> parent;
    vector<int> rank;

    void makeSet(int v) {
        parent[v] = v;
        rank[v] = 0;
    }

    int findSet(int v) {
        if (v == parent[v])
            return v;
        return parent[v] = findSet(parent[v]); // path compression
    }

    void unionSets(int a, int b) {
        a = findSet(a);
        b = findSet(b);
        if (a != b) {
            if (rank[a] < rank[b])
                swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b])
                rank[a]++;
        }
    }

    void kruskalMST() {
        vector<Edge> edges;
        for (int u = 0; u < vertices; u++) {
            for (auto& p : adjList[u]) {
                int v = p.first;
                int weight = p.second;
                if (u < v) { // to avoid duplicate edges
                    edges.push_back({u, v, weight});
                }
            }
        }

        sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b){ return a.weight < b.weight; });

        parent.resize(vertices);
        rank.resize(vertices);
        for (int i = 0; i < vertices; i++) {
            makeSet(i);
        }

        vector<Edge> mst;
        int totalWeight = 0;

        for (auto& edge : edges) {
            if (findSet(edge.u) != findSet(edge.v)) {
                unionSets(edge.u, edge.v);
                mst.push_back(edge);
                totalWeight += edge.weight;
            }
        }

        // Print the MST
        cout << "Minimum Spanning Tree:" << endl;
        for (auto& edge : mst) {
            cout << edge.u << " - " << edge.v << " : " << edge.weight << endl;
        }
        cout << "Total weight of MST: " << totalWeight << endl;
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
