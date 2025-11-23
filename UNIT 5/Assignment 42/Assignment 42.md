# Assignment No 42

## Write a Program to implement Prim’s algorithm to find minimum spanning tree of a user defined graph. Use Adjacency List to represent a graph.

## Theory

This program implements Prim's algorithm to find the Minimum Spanning Tree (MST) of a user-defined graph using an adjacency list representation. Prim's algorithm is a greedy algorithm that starts from an arbitrary vertex and grows the MST by adding the smallest edge that connects a vertex in the MST to a vertex outside it, until all vertices are included.

Key features of the implementation:
- **Adjacency List Representation**: A vector of vectors where each inner vector holds pairs of (weight, vertex) for connected edges. This is efficient for sparse graphs with O(V + E) space complexity.
- **Prim's Algorithm**: Uses a priority queue (min-heap) to always select the edge with the minimum weight. It maintains arrays for key values (minimum edge weights), inMST (to track included vertices), and parent (to reconstruct the tree).
- **Time Complexity**: O((V + E) log V) due to priority queue operations, where V is vertices and E is edges.
- **Space Complexity**: O(V + E) for the adjacency list and auxiliary arrays.

The algorithm ensures the graph is connected and undirected, producing a tree that connects all vertices with the minimum total edge weight.

## Code

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

typedef pair<int, int> pii_sdm; // pair<weight, vertex>

class Graph_sdm {
private:
    int vertices_sdm;
    vector<vector<pii_sdm>> adjList_sdm; // adjacency list: vector of vectors of pairs (weight, vertex)

public:
    Graph_sdm(int v_sdm) {
        vertices_sdm = v_sdm;
        adjList_sdm.resize(v_sdm);
    }

    void addEdge_sdm(int u_sdm, int v_sdm, int weight_sdm) {
        adjList_sdm[u_sdm].push_back({weight_sdm, v_sdm});
        adjList_sdm[v_sdm].push_back({weight_sdm, u_sdm}); // undirected graph
    }

    void displayAdjList_sdm() {
        cout << "Adjacency List:" << endl;
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            cout << i_sdm << ": ";
            for (auto& p_sdm : adjList_sdm[i_sdm]) {
                cout << "(" << p_sdm.second << ", " << p_sdm.first << ") ";
            }
            cout << endl;
        }
    }

    void primMST_sdm() {
        vector<int> key_sdm(vertices_sdm, INT_MAX); // key values to pick minimum weight edge
        vector<bool> inMST_sdm(vertices_sdm, false); // to represent set of vertices included in MST
        vector<int> parent_sdm(vertices_sdm, -1); // array to store constructed MST

        // Priority queue to pick minimum weight edge
        priority_queue<pii_sdm, vector<pii_sdm>, greater<pii_sdm>> pq_sdm; // min-heap: pair<weight, vertex>

        // Start from vertex 0
        int start_sdm = 0;
        key_sdm[start_sdm] = 0;
        pq_sdm.push({0, start_sdm}); // {weight, vertex}

        while (!pq_sdm.empty()) {
            int u_sdm = pq_sdm.top().second;
            pq_sdm.pop();

            if (inMST_sdm[u_sdm]) continue; // if already in MST, skip
            inMST_sdm[u_sdm] = true;

            // Traverse all adjacent vertices of u
            for (auto& neighbor_sdm : adjList_sdm[u_sdm]) {
                int v_sdm = neighbor_sdm.second;
                int weight_sdm = neighbor_sdm.first;

                // If v is not in MST and weight of (u,v) is smaller than current key of v
                if (!inMST_sdm[v_sdm] && weight_sdm < key_sdm[v_sdm]) {
                    key_sdm[v_sdm] = weight_sdm;
                    pq_sdm.push({key_sdm[v_sdm], v_sdm});
                    parent_sdm[v_sdm] = u_sdm;
                }
            }
        }

        // Print the MST
        cout << "Minimum Spanning Tree:" << endl;
        int totalWeight_sdm = 0;
        for (int i_sdm = 1; i_sdm < vertices_sdm; i_sdm++) {
            cout << parent_sdm[i_sdm] << " - " << i_sdm << " : " << key_sdm[i_sdm] << endl;
            totalWeight_sdm += key_sdm[i_sdm];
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

    g_sdm.primMST_sdm();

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
0 - 3 : 6
1 - 4 : 5
Total weight of MST: 16
```

## Conclusion

This program effectively demonstrates Prim's algorithm for finding the Minimum Spanning Tree using an adjacency list, which is suitable for sparse graphs. The implementation uses a priority queue for efficient edge selection, ensuring optimal performance. By allowing user-defined graphs, it provides a practical tool for understanding MST concepts. The adjacency list representation offers better space efficiency compared to matrices for graphs with fewer edges, and the algorithm guarantees a minimum weight tree connecting all vertices, applicable in network design, clustering, and optimization problems.
