# Assignment No 44

## Write a Program to implement Dijkstra’s algorithm to find shortest distance between two nodes of a user defined graph. Use Adjacency List to represent a graph.

## Theory

This program implements Dijkstra's algorithm to find the shortest distances from a starting node to all other nodes in a user-defined graph using an adjacency list representation. Dijkstra's algorithm is a greedy algorithm that finds the shortest path in a graph with non-negative edge weights by iteratively selecting the vertex with the smallest distance.

Key features of the implementation:
- **Adjacency List Representation**: An array of vectors where each vector holds pairs of (vertex, weight) for connected edges. This is efficient for sparse graphs with O(V + E) space complexity.
- **Dijkstra's Algorithm**: Uses a priority queue (min-heap) to always process the vertex with the current smallest distance. It relaxes edges to update distances if a shorter path is found.
- **Time Complexity**: O((V + E) log V) due to priority queue operations, where V is vertices and E is edges.
- **Space Complexity**: O(V + E) for the adjacency list and distance array.

The algorithm assumes non-negative weights and produces shortest paths from the start vertex to all reachable vertices.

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
    vector<pair<int, int>> adjList_sdm[100]; // adjacency list: array of vectors of pairs (vertex, weight)

public:
    Graph_sdm(int v_sdm) {
        vertices_sdm = v_sdm;
    }

    void addEdge_sdm(int u_sdm, int v_sdm, int weight_sdm) {
        adjList_sdm[u_sdm].push_back({v_sdm, weight_sdm});
        // For undirected graph, add both directions
        adjList_sdm[v_sdm].push_back({u_sdm, weight_sdm});
    }

    void displayAdjList_sdm() {
        cout << "Adjacency List:" << endl;
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            cout << i_sdm << ": ";
            for (auto& p_sdm : adjList_sdm[i_sdm]) {
                cout << "(" << p_sdm.first << ", " << p_sdm.second << ") ";
            }
            cout << endl;
        }
    }

    void dijkstra_sdm(int start_sdm) {
        vector<int> dist_sdm(vertices_sdm, INT_MAX);
        dist_sdm[start_sdm] = 0;

        // Priority queue: min-heap of pair<distance, vertex>
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq_sdm;
        pq_sdm.push({0, start_sdm});

        while (!pq_sdm.empty()) {
            int u_sdm = pq_sdm.top().second;
            int d_sdm = pq_sdm.top().first;
            pq_sdm.pop();

            if (d_sdm > dist_sdm[u_sdm]) continue; // outdated entry

            for (auto& neighbor_sdm : adjList_sdm[u_sdm]) {
                int v_sdm = neighbor_sdm.first;
                int weight_sdm = neighbor_sdm.second;

                if (dist_sdm[u_sdm] + weight_sdm < dist_sdm[v_sdm]) {
                    dist_sdm[v_sdm] = dist_sdm[u_sdm] + weight_sdm;
                    pq_sdm.push({dist_sdm[v_sdm], v_sdm});
                }
            }
        }

        // Print shortest distances
        cout << "Shortest distances from vertex " << start_sdm << ":" << endl;
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            if (dist_sdm[i_sdm] == INT_MAX) {
                cout << i_sdm << ": INF" << endl;
            } else {
                cout << i_sdm << ": " << dist_sdm[i_sdm] << endl;
            }
        }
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
    for (int i_sdm = 0; i_sdm < edges_sdm; i_sdm++) {
        int u_sdm, v_sdm, weight_sdm;
        cin >> u_sdm >> v_sdm >> weight_sdm;
        g_sdm.addEdge_sdm(u_sdm, v_sdm, weight_sdm);
    }

    g_sdm.displayAdjList_sdm();

    int start_sdm;
    cout << "Enter starting vertex for Dijkstra: ";
    cin >> start_sdm;

    g_sdm.dijkstra_sdm(start_sdm);

    return 0;
}
```

## Output
![alt text](image.png)
Sample output from running the program:

```
Enter number of vertices: 5
Enter number of edges: 7
Enter edges (u v weight):
0 1 4
0 2 1
1 2 2
1 3 5
2 3 8
2 4 10
3 4 2

Adjacency List:
0: (1, 4) (2, 1)
1: (0, 4) (2, 2) (3, 5)
2: (0, 1) (1, 2) (3, 8) (4, 10)
3: (1, 5) (2, 8) (4, 2)
4: (2, 10) (3, 2)

Enter starting vertex for Dijkstra: 0
Shortest distances from vertex 0:
0: 0
1: 3
2: 1
3: 8
4: 10
```

## Conclusion

This program effectively demonstrates Dijkstra's algorithm for finding shortest paths using an adjacency list, which is efficient for sparse graphs. The implementation uses a priority queue for optimal vertex selection, ensuring correctness for non-negative weights. By allowing user-defined graphs and start vertices, it provides a practical tool for understanding shortest path concepts. The adjacency list representation offers space efficiency, and the algorithm is applicable in routing, network optimization, and pathfinding problems.
