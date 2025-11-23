#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Edge {
    int u, v, weight;
};

bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

class Graph {
private:
    int vertices;
    vector<vector<int>> adjMatrix;

public:
    Graph(int v) {
        vertices = v;
        adjMatrix = vector<vector<int>>(v, vector<int>(v, 0));
    }

    void addEdge(int u, int v, int weight) {
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight; // For undirected graph
    }

    void displayMatrix() {
        cout << "Adjacency Matrix:" << endl;
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    vector<int> parent;

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }

    void unionSets(int u, int v) {
        int uRoot = find(u);
        int vRoot = find(v);
        parent[uRoot] = vRoot;
    }

    void kruskalMST() {
        vector<Edge> edges;
        for (int i = 0; i < vertices; i++) {
            for (int j = i + 1; j < vertices; j++) {
                if (adjMatrix[i][j] != 0) {
                    edges.push_back({i, j, adjMatrix[i][j]});
                }
            }
        }

        sort(edges.begin(), edges.end(), compare);

        parent.resize(vertices);
        for (int i = 0; i < vertices; i++) {
            parent[i] = i;
        }

        vector<Edge> mst;
        int totalWeight = 0;

        for (auto& edge : edges) {
            if (find(edge.u) != find(edge.v)) {
                mst.push_back(edge);
                totalWeight += edge.weight;
                unionSets(edge.u, edge.v);
            }
        }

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

    g.displayMatrix();
    g.kruskalMST();

    return 0;
}
