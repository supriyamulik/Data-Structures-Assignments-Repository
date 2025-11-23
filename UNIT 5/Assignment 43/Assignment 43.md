# Assignment No 43

## Write a Program to implement Kruskal’s algorithm to find the minimum spanning tree of a user defined graph. Use Adjacency List to represent a graph.

## Theory

This program implements Kruskal's algorithm to find the Minimum Spanning Tree (MST) of a user-defined graph using an adjacency list representation. Kruskal's algorithm is a greedy algorithm that sorts all edges by weight and adds them to the MST if they do not form a cycle, using a Union-Find data structure to detect cycles.

Key features of the implementation:
- **Adjacency List Representation**: A vector of vectors where each inner vector holds pairs of (vertex, weight) for connected edges. This is efficient for sparse graphs with O(V + E) space complexity.
- **Kruskal's Algorithm**: Sorts edges by weight and uses Union-Find with path compression and union by rank for efficient cycle detection. It builds the MST by adding edges that connect different components.
- **Union-Find Structure**: Includes makeSet, findSet (with path compression), and unionSets (with union by rank) to manage disjoint sets.
- **Time Complexity**: O(E log E) due to sorting edges, where E is edges; Union-Find operations are nearly O(1) amortized.
- **Space Complexity**: O(V + E) for the adjacency list and Union-Find arrays.

The algorithm assumes the graph is connected and undirected, producing a tree with the minimum total edge weight.

## Code

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge_sdm {
    int u_sdm, v_sdm, weight_sdm;
};

class Graph_sdm {
private:
    int vertices_sdm;
    vector<vector<pair<int, int>>> adjList_sdm; // adjacency list: vector of vectors of pairs (vertex, weight)

public:
    Graph_sdm(int v_sdm) {
        vertices_sdm = v_sdm;
        adjList_sdm.resize(v_sdm);
    }

    void addEdge_sdm(int u_sdm, int v_sdm, int weight_sdm) {
        adjList_sdm[u_sdm].push_back({v_sdm, weight_sdm});
        adjList_sdm[v_sdm].push_back({u_sdm, weight_sdm}); // undirected graph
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

    // Union-Find structure for Kruskal's algorithm
    vector<int> parent_sdm;
    vector<int> rank_sdm;

    void makeSet_sdm(int v_sdm) {
        parent_sdm[v_sdm] = v_sdm;
        rank_sdm[v_sdm] = 0;
    }

    int findSet_sdm(int v_sdm) {
        if (v_sdm == parent_sdm[v_sdm])
            return v_sdm;
        return parent_sdm[v_sdm] = findSet_sdm(parent_sdm[v_sdm]); // path compression
    }

    void unionSets_sdm(int a_sdm, int b_sdm) {
        a_sdm = findSet_sdm(a_sdm);
        b_sdm = findSet_sdm(b_sdm);
        if (a_sdm != b_sdm) {
            if (rank_sdm[a_sdm] < rank_sdm[b_sdm])
                swap(a_sdm, b_sdm);
            parent_sdm[b_sdm] = a_sdm;
            if (rank_sdm[a_sdm] == rank_sdm[b_sdm])
                rank_sdm[a_sdm]++;
        }
    }

    void kruskalMST_sdm() {
        vector<Edge_sdm> edges_sdm;
        for (int u_sdm = 0; u_sdm < vertices_sdm; u_sdm++) {
            for (auto& p_sdm : adjList_sdm[u_sdm]) {
                int v_sdm = p_sdm.first;
                int weight_sdm = p_sdm.second;
                if (u_sdm < v_sdm) { // to avoid duplicate edges
                    edges_sdm.push_back({u_sdm, v_sdm, weight_sdm});
                }
            }
        }

        sort(edges_sdm.begin(), edges_sdm.end(), [](const Edge_sdm& a_sdm, const Edge_sdm& b_sdm){ return a_sdm.weight_sdm < b_sdm.weight_sdm; });

        parent_sdm.resize(vertices_sdm);
        rank_sdm.resize(vertices_sdm);
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            makeSet_sdm(i_sdm);
        }

        vector<Edge_sdm> mst_sdm;
        int totalWeight_sdm = 0;

        for (auto& edge_sdm : edges_sdm) {
            if (findSet_sdm(edge_sdm.u_sdm) != findSet_sdm(edge_sdm.v_sdm)) {
                unionSets_sdm(edge_sdm.u_sdm, edge_sdm.v_sdm);
                mst_sdm.push_back(edge_sdm);
                totalWeight_sdm += edge_sdm.weight_sdm;
            }
        }

        // Print the MST
        cout << "Minimum Spanning Tree:" << endl;
        for (auto& edge_sdm : mst_sdm) {
            cout << edge_sdm.u_sdm << " - " << edge_sdm.v_sdm << " : " << edge_sdm.weight_sdm << endl;
        }
        cout << "Total weight of MST: " << totalWeight_sdm << endl;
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

    g_sdm.kruskalMST_sdm();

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

Minimum Spanning Tree:
0 - 1 : 2
1 - 2 : 3
1 - 4 : 5
0 - 3 : 6
Total weight of MST: 16
```

## Conclusion

This program effectively demonstrates Kruskal's algorithm for finding the Minimum Spanning Tree using an adjacency list, which is ideal for sparse graphs. The implementation leverages sorting and Union-Find for cycle detection, ensuring efficiency. By allowing user-defined graphs, it provides a practical tool for understanding MST concepts. The adjacency list representation offers space efficiency, and the algorithm guarantees a minimum weight tree, applicable in network design and optimization problems.
