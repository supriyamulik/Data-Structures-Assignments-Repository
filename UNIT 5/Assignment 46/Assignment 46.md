# Assignment No 46

## Write a Program to implement Kruskal’s algorithm to find the minimum spanning tree of a user defined graph. Use Adjacency Matrix to represent a graph.

## Theory

This program implements Kruskal's algorithm to find the Minimum Spanning Tree (MST) of a user-defined graph using an adjacency matrix representation. Kruskal's algorithm is a greedy algorithm that sorts all edges by weight and adds them to the MST if they do not form a cycle, using a Union-Find data structure to detect cycles.

Key features of the implementation:
- **Adjacency Matrix Representation**: A 2D vector of size n x n where n is the number of vertices. A value indicates the edge weight between vertices, 0 indicates no edge. This uses O(n²) space, suitable for dense graphs.
- **Kruskal's Algorithm**: Sorts edges by weight and uses Union-Find with path compression and union by rank for efficient cycle detection. It builds the MST by adding edges that connect different components.
- **Union-Find Structure**: Includes find (with path compression) and unionSets operations to manage disjoint sets.
- **Time Complexity**: O(E log E) due to sorting edges, where E is edges; Union-Find operations are nearly O(1) amortized.
- **Space Complexity**: O(V²) for the adjacency matrix, where V is vertices.

The algorithm assumes the graph is connected and undirected, producing a tree with the minimum total edge weight.

## Code

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Edge_sdm {
    int u_sdm, v_sdm, weight_sdm;
};

bool compare_sdm(Edge_sdm a_sdm, Edge_sdm b_sdm) {
    return a_sdm.weight_sdm < b_sdm.weight_sdm;
}

class Graph_sdm {
private:
    int vertices_sdm;
    vector<vector<int>> adjMatrix_sdm;

public:
    Graph_sdm(int v_sdm) {
        vertices_sdm = v_sdm;
        adjMatrix_sdm = vector<vector<int>>(v_sdm, vector<int>(v_sdm, 0));
    }

    void addEdge_sdm(int u_sdm, int v_sdm, int weight_sdm) {
        adjMatrix_sdm[u_sdm][v_sdm] = weight_sdm;
        adjMatrix_sdm[v_sdm][u_sdm] = weight_sdm; // For undirected graph
    }

    void displayMatrix_sdm() {
        cout << "Adjacency Matrix:" << endl;
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            for (int j_sdm = 0; j_sdm < vertices_sdm; j_sdm++) {
                cout << adjMatrix_sdm[i_sdm][j_sdm] << " ";
            }
            cout << endl;
        }
    }

    vector<int> parent_sdm;

    int find_sdm(int i_sdm) {
        if (parent_sdm[i_sdm] == i_sdm) return i_sdm;
        return parent_sdm[i_sdm] = find_sdm(parent_sdm[i_sdm]);
    }

    void unionSets_sdm(int u_sdm, int v_sdm) {
        int uRoot_sdm = find_sdm(u_sdm);
        int vRoot_sdm = find_sdm(v_sdm);
        parent_sdm[uRoot_sdm] = vRoot_sdm;
    }

    void kruskalMST_sdm() {
        vector<Edge_sdm> edges_sdm;
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            for (int j_sdm = i_sdm + 1; j_sdm < vertices_sdm; j_sdm++) {
                if (adjMatrix_sdm[i_sdm][j_sdm] != 0) {
                    edges_sdm.push_back({i_sdm, j_sdm, adjMatrix_sdm[i_sdm][j_sdm]});
                }
            }
        }

        sort(edges_sdm.begin(), edges_sdm.end(), compare_sdm);

        parent_sdm.resize(vertices_sdm);
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            parent_sdm[i_sdm] = i_sdm;
        }

        vector<Edge_sdm> mst_sdm;
        int totalWeight_sdm = 0;

        for (auto& edge_sdm : edges_sdm) {
            if (find_sdm(edge_sdm.u_sdm) != find_sdm(edge_sdm.v_sdm)) {
                mst_sdm.push_back(edge_sdm);
                totalWeight_sdm += edge_sdm.weight_sdm;
                unionSets_sdm(edge_sdm.u_sdm, edge_sdm.v_sdm);
            }
        }

        cout << "Minimum Spanning Tree:" << endl;
        for (auto& edge_sdm : mst_sdm) {
            cout << edge_sdm.u_sdm << " - " << edge_sdm.v_sdm << " : " << edge_sdm.weight_sdm << endl;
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
    for (int i_sdm = 0; i_sdm < edges_sdm; i_sdm++) {
        int u_sdm, v_sdm, weight_sdm;
        cin >> u_sdm >> v_sdm >> weight_sdm;
        g_sdm.addEdge_sdm(u_sdm, v_sdm, weight_sdm);
    }

    g_sdm.displayMatrix_sdm();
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

Adjacency Matrix:
0 2 0 6 0
2 0 3 8 5
0 3 0 0 7
6 8 0 0 9
0 5 7 9 0

Minimum Spanning Tree:
0 - 1 : 2
1 - 2 : 3
1 - 4 : 5
0 - 3 : 6
Total weight: 16
```

## Conclusion

This program effectively demonstrates Kruskal's algorithm for finding the Minimum Spanning Tree using an adjacency matrix, which is suitable for dense graphs. The implementation leverages sorting and Union-Find for cycle detection, ensuring efficiency. By allowing user-defined graphs, it provides a practical tool for understanding MST concepts. The adjacency matrix representation offers simplicity for edge queries, and the algorithm guarantees a minimum weight tree, applicable in network design and optimization problems.
