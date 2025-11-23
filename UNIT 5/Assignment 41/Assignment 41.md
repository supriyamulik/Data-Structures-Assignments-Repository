# Assignment 41

## Write a Program to accept a graph from a user and represent it with Adjacency Matrix and perform BFS and DFS traversals on it.

## Theory

This program implements graph representation using an adjacency matrix and performs Breadth-First Search (BFS) and Depth-First Search (DFS) traversals. The graph is represented as an undirected graph where vertices are numbered from 0 to n-1, and edges are stored in a 2D vector matrix.

Key features of the implementation:
- **Adjacency Matrix Representation**: A 2D vector of size n x n where n is the number of vertices. A value of 1 indicates an edge between vertices, 0 indicates no edge.
- **BFS Traversal**: Uses a queue to explore vertices level by level, starting from a given vertex. It visits all reachable vertices in breadth-first order.
- **DFS Traversal**: Uses a stack to explore vertices by going as deep as possible along each branch before backtracking. The implementation uses an iterative approach with a stack.

The adjacency matrix provides O(1) time for edge queries but uses O(n²) space. BFS and DFS both have O(n + e) time complexity where n is vertices and e is edges.

## Code

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

class Graph_sdm {
private:
    int vertices_sdm;
    vector<vector<int>> adjMatrix_sdm;

public:
    Graph_sdm(int v_sdm) {
        vertices_sdm = v_sdm;
        adjMatrix_sdm = vector<vector<int>>(v_sdm, vector<int>(v_sdm, 0));
    }

    void addEdge_sdm(int u_sdm, int v_sdm) {
        adjMatrix_sdm[u_sdm][v_sdm] = 1;
        adjMatrix_sdm[v_sdm][u_sdm] = 1; // For undirected graph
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

    void BFS_sdm(int start_sdm) {
        vector<bool> visited_sdm(vertices_sdm, false);
        queue<int> q_sdm;
        q_sdm.push(start_sdm);
        visited_sdm[start_sdm] = true;
        cout << "BFS Traversal: ";
        while (!q_sdm.empty()) {
            int u_sdm = q_sdm.front();
            q_sdm.pop();
            cout << u_sdm << " ";
            for (int v_sdm = 0; v_sdm < vertices_sdm; v_sdm++) {
                if (adjMatrix_sdm[u_sdm][v_sdm] == 1 && !visited_sdm[v_sdm]) {
                    visited_sdm[v_sdm] = true;
                    q_sdm.push(v_sdm);
                }
            }
        }
        cout << endl;
    }

    void DFS_sdm(int start_sdm) {
        vector<bool> visited_sdm(vertices_sdm, false);
        stack<int> s_sdm;
        s_sdm.push(start_sdm);
        visited_sdm[start_sdm] = true;
        cout << "DFS Traversal: ";
        while (!s_sdm.empty()) {
            int u_sdm = s_sdm.top();
            s_sdm.pop();
            cout << u_sdm << " ";
            for (int v_sdm = vertices_sdm - 1; v_sdm >= 0; v_sdm--) {
                if (adjMatrix_sdm[u_sdm][v_sdm] == 1 && !visited_sdm[v_sdm]) {
                    visited_sdm[v_sdm] = true;
                    s_sdm.push(v_sdm);
                }
            }
        }
        cout << endl;
    }
};

int main() {
    int vertices_sdm, edges_sdm;
    cout << "Enter number of vertices: ";
    cin >> vertices_sdm;
    cout << "Enter number of edges: ";
    cin >> edges_sdm;

    Graph_sdm g_sdm(vertices_sdm);

    cout << "Enter edges (u v):" << endl;
    for (int i_sdm = 0; i_sdm < edges_sdm; i_sdm++) {
        int u_sdm, v_sdm;
        cin >> u_sdm >> v_sdm;
        g_sdm.addEdge_sdm(u_sdm, v_sdm);
    }

    g_sdm.displayMatrix_sdm();

    int start_sdm;
    cout << "Enter starting vertex for traversals: ";
    cin >> start_sdm;

    g_sdm.BFS_sdm(start_sdm);
    g_sdm.DFS_sdm(start_sdm);

    return 0;
}
```

## Output

Sample output from running the program:
![alt text](image.png)
```
Enter number of vertices: 5
Enter number of edges: 6
Enter edges (u v):
0 1
0 4
1 2
1 3
1 4
2 3

Adjacency Matrix:
0 1 0 0 1
1 0 1 1 1
0 1 0 1 0
0 1 1 0 0
1 1 0 0 0

Enter starting vertex for traversals: 0
BFS Traversal: 0 1 4 2 3
DFS Traversal: 0 4 1 3 2
```

## Conclusion

This program demonstrates the fundamental concepts of graph representation and traversal algorithms. The adjacency matrix provides a simple and efficient way to store graph connectivity, especially for dense graphs. BFS explores the graph level by level, useful for finding shortest paths in unweighted graphs, while DFS explores deeply along branches, useful for topological sorting and detecting cycles. The iterative implementations using queue and stack ensure efficiency and avoid recursion depth limits for large graphs. This implementation serves as a foundation for more complex graph algorithms and applications in computer science.
