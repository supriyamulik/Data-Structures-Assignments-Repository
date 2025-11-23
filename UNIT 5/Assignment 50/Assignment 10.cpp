#include <iostream>
#include <vector>
#include <queue>
#include <limits.h>

using namespace std;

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

            for (auto& neighbor : adjList[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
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

    g.displayAdjList();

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
