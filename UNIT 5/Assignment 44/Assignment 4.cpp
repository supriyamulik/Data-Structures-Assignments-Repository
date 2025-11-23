#include <iostream>
#include <vector>
#include <queue>
#include <limits.h>

using namespace std;

class Graph {
private:
    int vertices;
    vector<pair<int, int>> adjList[100]; // adjacency list: array of vectors of pairs (vertex, weight)

public:
    Graph(int v) {
        vertices = v;
    }

    void addEdge(int u, int v, int weight) {
        adjList[u].push_back({v, weight});
        // For undirected graph, add both directions
        adjList[v].push_back({u, weight});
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

    void dijkstra(int start) {
        vector<int> dist(vertices, INT_MAX);
        dist[start] = 0;

        // Priority queue: min-heap of pair<distance, vertex>
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, start});

        while (!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();

            if (d > dist[u]) continue; // outdated entry

            for (auto& neighbor : adjList[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pq.push({dist[v], v});
                }
            }
        }

        // Print shortest distances
        cout << "Shortest distances from vertex " << start << ":" << endl;
        for (int i = 0; i < vertices; i++) {
            if (dist[i] == INT_MAX) {
                cout << i << ": INF" << endl;
            } else {
                cout << i << ": " << dist[i] << endl;
            }
        }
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

    int start;
    cout << "Enter starting vertex for Dijkstra: ";
    cin >> start;

    g.dijkstra(start);

    return 0;
}
