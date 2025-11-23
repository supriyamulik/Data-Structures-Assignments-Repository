# Assignment No 50

# Write a Program to implement Dijkstra’s algorithm to find shortest distance between two nodes of a user defined graph. Use Adjacency List to represent a graph.

## Theory
Dijkstra’s algorithm is a greedy algorithm used to find the shortest path between nodes in a graph, which may represent, for example, road networks. It was conceived by computer scientist Edsger W. Dijkstra in 1956 and published three years later. The algorithm works by maintaining a set of nodes whose shortest distance from the source is known and repeatedly selecting the node with the smallest tentative distance to explore its neighbors. It uses a priority queue to efficiently select the next node to process.

The algorithm assumes that all edge weights are non-negative. It starts by setting the distance to the source node as 0 and all other nodes as infinity. Then, it iteratively relaxes the edges, updating the shortest distances as it explores the graph. The process continues until all nodes have been visited or the priority queue is empty.

Key components:
- **Adjacency List**: A list of lists where each index represents a vertex, and the list contains pairs of (neighbor, weight).
- **Priority Queue**: Used to always expand the node with the currently smallest distance.
- **Distance Array**: Keeps track of the shortest distance from the source to each node.

Time complexity: O((V + E) log V) where V is the number of vertices and E is the number of edges, due to priority queue operations.

## Code

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <limits.h>

using namespace std;

class Graph_sdm {
private:
    int vertices_sdm;
    vector<vector<pair<int, int>>> adjList_sdm;

public:
    Graph_sdm(int v) {
        vertices_sdm = v;
        adjList_sdm.resize(v);
    }

    void addEdge_sdm(int u, int v, int weight) {
        adjList_sdm[u].push_back({v, weight});
        adjList_sdm[v].push_back({u, weight}); // For undirected graph
    }

    void displayAdjList_sdm() {
        cout << "Adjacency List:" << endl;
        for (int i = 0; i < vertices_sdm; i++) {
            cout << i << ": ";
            for (auto& p : adjList_sdm[i]) {
                cout << "(" << p.first << ", " << p.second << ") ";
            }
            cout << endl;
        }
    }

    int dijkstra_sdm(int start, int end) {
        vector<int> dist_sdm(vertices_sdm, INT_MAX);
        dist_sdm[start] = 0;

        // Priority queue: min-heap of pair<distance, vertex>
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq_sdm;
        pq_sdm.push({0, start});

        while (!pq_sdm.empty()) {
            int u = pq_sdm.top().second;
            int d = pq_sdm.top().first;
            pq_sdm.pop();

            if (d > dist_sdm[u]) continue; // outdated entry

            for (auto& neighbor : adjList_sdm[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

                if (dist_sdm[u] + weight < dist_sdm[v]) {
                    dist_sdm[v] = dist_sdm[u] + weight;
                    pq_sdm.push({dist_sdm[v], v});
                }
            }
        }

        return dist_sdm[end];
    }
};

int main() {
    int vertices_sdm, edges_sdm;
    cout << "Enter number of vertices: ";
    cin >> vertices_sdm;
    cout << "Enter number of edges: ";
    cin >> edges_sdm;

    Graph_sdm g_sdm(vertices_sdm);

    cout << "Enter edges (u v weight):" << endl;
    for (int i = 0; i < edges_sdm; i++) {
        int u, v, weight;
        cin >> u >> v >> weight;
        g_sdm.addEdge_sdm(u, v, weight);
    }

    g_sdm.displayAdjList_sdm();

    int start_sdm, end_sdm;
    cout << "Enter starting vertex: ";
    cin >> start_sdm;
    cout << "Enter ending vertex: ";
    cin >> end_sdm;

    int shortestDist_sdm = g_sdm.dijkstra_sdm(start_sdm, end_sdm);
    if (shortestDist_sdm == INT_MAX) {
        cout << "No path exists between " << start_sdm << " and " << end_sdm << endl;
    } else {
        cout << "Shortest distance from " << start_sdm << " to " << end_sdm << " is: " << shortestDist_sdm << endl;
    }

    return 0;
}
```

## Output
Sample Input:
```
Enter number of vertices: 5
Enter number of edges: 6
Enter edges (u v weight):
0 1 4
0 2 1
1 2 2
1 3 5
2 3 8
3 4 3
Adjacency List:
0: (1, 4) (2, 1)
1: (0, 4) (2, 2) (3, 5)
2: (0, 1) (1, 2) (3, 8)
3: (1, 5) (2, 8) (4, 3)
4: (3, 3)
Enter starting vertex: 0
Enter ending vertex: 4
```

Sample Output:
```
Shortest distance from 0 to 4 is: 11
```

## Conclusion
Dijkstra’s algorithm successfully computes the shortest path in a graph with non-negative edge weights using an adjacency list representation. The implementation demonstrates the use of a priority queue for efficiency. The program handles user input for graph construction and path queries, providing clear output for the adjacency list and shortest distances. This approach is suitable for sparse graphs due to the adjacency list structure but can be optimized further for dense graphs using adjacency matrices. Overall, the algorithm is fundamental in routing, navigation, and network optimization applications.
