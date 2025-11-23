# Assignment No 49

# Write a Program to implement Kruskal’s algorithm to find the minimum spanning tree of a user defined graph. Use Adjacency List to represent a graph.

## Theory
Kruskal’s algorithm is a greedy algorithm that finds a minimum spanning tree (MST) for a weighted undirected graph. It works by sorting all the edges in non-decreasing order of their weight and adding them to the MST one by one, as long as they do not form a cycle. The algorithm uses a disjoint-set data structure (Union-Find) to detect cycles efficiently.

The algorithm assumes the graph is connected and undirected with non-negative edge weights. It starts by sorting all edges by weight. Then, it iterates through the sorted edges, adding an edge to the MST if it connects two different components (i.e., no cycle is formed). This is checked using the Union-Find structure, which supports finding the set of a vertex and merging sets.

Key components:
- **Adjacency List**: A list of lists where each index represents a vertex, and the list contains pairs of (neighbor, weight).
- **Edge List**: A collection of all edges with their weights, used for sorting.
- **Union-Find (Disjoint Set)**: Provides find and union operations to manage components and detect cycles.
  - **Find**: Determines the root of the set containing a vertex, with path compression for efficiency.
  - **Union**: Merges two sets, using union by rank to keep the tree balanced.

Time complexity: O(E log E) where E is the number of edges, dominated by sorting the edges.

## Code

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge_sdm {
    int weight_sdm, u_sdm, v_sdm;
};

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

    // Union-Find structure
    vector<int> parent_sdm;
    vector<int> rank_sdm;

    void makeSet_sdm(int v) {
        parent_sdm[v] = v;
        rank_sdm[v] = 0;
    }

    int findSet_sdm(int v) {
        if (parent_sdm[v] != v) {
            parent_sdm[v] = findSet_sdm(parent_sdm[v]); // Path compression
        }
        return parent_sdm[v];
    }

    void unionSets_sdm(int u, int v) {
        int rootU_sdm = findSet_sdm(u);
        int rootV_sdm = findSet_sdm(v);
        if (rootU_sdm != rootV_sdm) {
            if (rank_sdm[rootU_sdm] > rank_sdm[rootV_sdm]) {
                parent_sdm[rootV_sdm] = rootU_sdm;
            } else if (rank_sdm[rootU_sdm] < rank_sdm[rootV_sdm]) {
                parent_sdm[rootU_sdm] = rootV_sdm;
            } else {
                parent_sdm[rootV_sdm] = rootU_sdm;
                rank_sdm[rootU_sdm]++;
            }
        }
    }

    void kruskalMST_sdm() {
        parent_sdm.resize(vertices_sdm);
        rank_sdm.resize(vertices_sdm);
        for (int i = 0; i < vertices_sdm; i++) {
            makeSet_sdm(i);
        }

        // Collect all edges
        vector<Edge_sdm> edges_sdm;
        for (int u = 0; u < vertices_sdm; u++) {
            for (auto& p : adjList_sdm[u]) {
                int v = p.first;
                int weight = p.second;
                if (u < v) { // To avoid duplicates
                    edges_sdm.push_back({weight, u, v});
                }
            }
        }

        // Sort edges by weight
        sort(edges_sdm.begin(), edges_sdm.end(), [](const Edge_sdm& a, const Edge_sdm& b) {
            return a.weight_sdm < b.weight_sdm;
        });

        // Kruskal's algorithm
        vector<Edge_sdm> mst_sdm;
        int totalWeight_sdm = 0;
        for (auto& edge : edges_sdm) {
            int weight = edge.weight_sdm, u = edge.u_sdm, v = edge.v_sdm;
            if (findSet_sdm(u) != findSet_sdm(v)) {
                unionSets_sdm(u, v);
                mst_sdm.push_back({weight, u, v});
                totalWeight_sdm += weight;
            }
        }

        // Display MST
        cout << "Minimum Spanning Tree:" << endl;
        for (auto& edge : mst_sdm) {
            cout << edge.u_sdm << " - " << edge.v_sdm << " : " << edge.weight_sdm << endl;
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

    g_sdm.kruskalMST_sdm();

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
Kruskal’s algorithm successfully constructs a minimum spanning tree for a connected undirected graph with non-negative weights using an adjacency list representation. The implementation uses a disjoint-set data structure with path compression and union by rank for efficient cycle detection. The program accepts user input for graph construction and displays the MST edges along with the total weight. This approach is efficient for sparse graphs and is widely used in network design and clustering applications where minimizing connection costs is key.
