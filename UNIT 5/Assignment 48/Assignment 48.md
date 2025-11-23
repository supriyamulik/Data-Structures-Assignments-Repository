# Assignment No 48

# Title : Write a Program to implement Prim’s algorithm to find minimum spanning tree of a user defined graph. Use Adjacency List to represent a graph.

## Theory
Prim’s algorithm is a greedy algorithm that finds a minimum spanning tree (MST) for a weighted undirected graph. It starts from an arbitrary vertex and grows the MST by adding the smallest edge that connects a vertex in the MST to a vertex outside it, without forming a cycle. The algorithm uses a priority queue to always select the next edge with the minimum weight.

The algorithm assumes the graph is connected and undirected with non-negative edge weights. It maintains three arrays: key (minimum weight to connect to MST), parent (to track the MST edges), and visited (to mark included vertices). It begins by initializing the key of the start vertex to 0 and pushing it into the priority queue. In each step, it extracts the vertex with the smallest key, marks it visited, and updates the keys of its unvisited neighbors if a smaller weight is found.

Key components:
- **Adjacency List**: A list of lists where each index represents a vertex, and the list contains pairs of (neighbor, weight).
- **Priority Queue**: Used to select the vertex with the smallest key value efficiently.
- **Key Array**: Stores the minimum weight edge connecting each vertex to the MST.
- **Parent Array**: Keeps track of the parent of each vertex in the MST.

Time complexity: O((V + E) log V) where V is the number of vertices and E is the number of edges, dominated by priority queue operations.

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

    void primMST_sdm() {
        vector<int> key_sdm(vertices_sdm, INT_MAX);
        vector<int> parent_sdm(vertices_sdm, -1);
        vector<bool> visited_sdm(vertices_sdm, false);

        // Priority queue: min-heap of pair<weight, vertex>
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq_sdm;

        int start_sdm = 0; // Start from vertex 0
        key_sdm[start_sdm] = 0;
        pq_sdm.push({0, start_sdm});

        while (!pq_sdm.empty()) {
            int u = pq_sdm.top().second;
            pq_sdm.pop();

            if (visited_sdm[u]) continue;
            visited_sdm[u] = true;

            for (auto& neighbor : adjList_sdm[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

                if (!visited_sdm[v] && weight < key_sdm[v]) {
                    key_sdm[v] = weight;
                    parent_sdm[v] = u;
                    pq_sdm.push({key_sdm[v], v});
                }
            }
        }

        // Display MST
        cout << "Minimum Spanning Tree:" << endl;
        int totalWeight_sdm = 0;
        for (int i = 1; i < vertices_sdm; i++) {
            if (parent_sdm[i] != -1) {
                cout << parent_sdm[i] << " - " << i << " : " << key_sdm[i] << endl;
                totalWeight_sdm += key_sdm[i];
            }
        }
        cout << "Total weight: " << totalWeight_sdm << endl;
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

    g_sdm.primMST_sdm();

    return 0;
}
```

## Output
![alt text](image.png)
Sample Input:
```
Enter number of vertices: 5
Enter number of edges: 7
Enter edges (u v weight):
0 1 2
0 3 6
1 2 3
1 3 8
1 4 5
2 4 7
3 4 9
Adjacency List:
0: (1, 2) (3, 6)
1: (0, 2) (2, 3) (3, 8) (4, 5)
2: (1, 3) (4, 7)
3: (0, 6) (1, 8) (4, 9)
4: (1, 5) (2, 7) (3, 9)
```

Sample Output:
```
Minimum Spanning Tree:
0 - 1 : 2
1 - 2 : 3
1 - 4 : 5
0 - 3 : 6
Total weight: 16
```

## Conclusion
Prim’s algorithm effectively constructs a minimum spanning tree for a connected undirected graph with non-negative weights using an adjacency list representation. The implementation leverages a priority queue for optimal edge selection, ensuring efficiency. The program accepts user input for graph construction and displays the MST edges along with the total weight. This approach is particularly efficient for sparse graphs due to the adjacency list structure. Overall, Prim’s algorithm is essential in network design, clustering, and optimization problems where minimizing total connection cost is crucial.
