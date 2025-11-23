#include <iostream>
#include <vector>
#include <queue>
#include <limits.h>

using namespace std;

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

    int dijkstra(int start, int end) {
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

            for (int v = 0; v < vertices; v++) {
                if (adjMatrix[u][v] != 0 && dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v];
                    pq.push({dist[v], v});
                }
            }
        }

        return dist[end];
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

    int start, end;
    cout << "Enter starting vertex: ";
    cin >> start;
    cout << "Enter ending vertex: ";
    cin >> end;

    int shortestDist = g.dijkstra(start, end);
    if (shortestDist == INT_MAX) {
        cout << "No path exists between " << start << " and " << end << endl;
    } else {
        cout << "Shortest distance from " << start << " to " << end << " is: " << shortestDist << endl;
    }

    return 0;
}
