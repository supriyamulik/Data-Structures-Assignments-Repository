#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

typedef pair<int, int> pii; // pair<weight, vertex>

class Graph {
private:
    int vertices;
    vector<vector<pii>> adjList; // adjacency list: vector of vectors of pairs (weight, vertex)

public:
    Graph(int v) {
        vertices = v;
        adjList.resize(v);
    }

    void addEdge(int u, int v, int weight) {
        adjList[u].push_back({weight, v});
        adjList[v].push_back({weight, u}); // undirected graph
    }

    void displayAdjList() {
        cout << "Adjacency List:" << endl;
        for (int i = 0; i < vertices; i++) {
            cout << i << ": ";
            for (auto& p : adjList[i]) {
                cout << "(" << p.second << ", " << p.first << ") ";
            }
            cout << endl;
        }
    }

    void primMST() {
        vector<int> key(vertices, INT_MAX); // key values to pick minimum weight edge
        vector<bool> inMST(vertices, false); // to represent set of vertices included in MST
        vector<int> parent(vertices, -1); // array to store constructed MST

        // Priority queue to pick minimum weight edge
        priority_queue<pii, vector<pii>, greater<pii>> pq; // min-heap: pair<weight, vertex>

        // Start from vertex 0
        int start = 0;
        key[start] = 0;
        pq.push({0, start}); // {weight, vertex}

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (inMST[u]) continue; // if already in MST, skip
            inMST[u] = true;

            // Traverse all adjacent vertices of u
            for (auto& neighbor : adjList[u]) {
                int v = neighbor.second;
                int weight = neighbor.first;

                // If v is not in MST and weight of (u,v) is smaller than current key of v
                if (!inMST[v] && weight < key[v]) {
                    key[v] = weight;
                    pq.push({key[v], v});
                    parent[v] = u;
                }
            }
        }

        // Print the MST
        cout << "Minimum Spanning Tree:" << endl;
        int totalWeight = 0;
        for (int i = 1; i < vertices; i++) {
            cout << parent[i] << " - " << i << " : " << key[i] << endl;
            totalWeight += key[i];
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

    g.primMST();

    return 0;
}
