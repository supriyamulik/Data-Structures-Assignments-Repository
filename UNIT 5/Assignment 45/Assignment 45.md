# Assignment No 45

## Write a Program to accept a graph from a user and represent it with Adjacency List and perform BFS and DFS traversals on it.

## Theory

This program implements graph representation using an adjacency list and performs Breadth-First Search (BFS) and Depth-First Search (DFS) traversals on a user-defined graph. The graph is represented as an undirected graph where vertices are numbered from 0 to n-1, and edges are stored in vectors.

Key features of the implementation:
- **Adjacency List Representation**: An array of vectors where each vector holds the list of adjacent vertices. This is efficient for sparse graphs with O(V + E) space complexity, where V is vertices and E is edges.
- **BFS Traversal**: Uses a queue to explore vertices level by level, starting from a given vertex. It visits all reachable vertices in breadth-first order, useful for finding shortest paths in unweighted graphs.
- **DFS Traversal**: Uses a stack to explore vertices by going as deep as possible along each branch before backtracking. The implementation uses an iterative approach with a stack to avoid recursion depth limits.
- **Time Complexity**: Both BFS and DFS have O(V + E) time complexity.

The adjacency list provides better space efficiency compared to matrices for graphs with fewer edges, and the traversals serve as foundations for more complex graph algorithms.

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
    vector<int> adjList_sdm[100]; // adjacency list: array of vectors

public:
    Graph_sdm(int v_sdm) {
        vertices_sdm = v_sdm;
    }

    void addEdge_sdm(int u_sdm, int v_sdm) {
        adjList_sdm[u_sdm].push_back(v_sdm);
        adjList_sdm[v_sdm].push_back(u_sdm); // For undirected graph
    }

    void displayAdjList_sdm() {
        cout << "Adjacency List:" << endl;
        for (int i_sdm = 0; i_sdm < vertices_sdm; i_sdm++) {
            cout << i_sdm << ": ";
            for (int j_sdm : adjList_sdm[i_sdm]) {
                cout << j_sdm << " ";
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
            for (int v_sdm : adjList_sdm[u_sdm]) {
                if (!visited_sdm[v_sdm]) {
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
            for (int i_sdm = adjList_sdm[u_sdm].size() - 1; i_sdm >= 0; i_sdm--) {
                int v_sdm = adjList_sdm[u_sdm][i_sdm];
                if (!visited_sdm[v_sdm]) {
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

    g_sdm.displayAdjList_sdm();

    int start_sdm;
    cout << "Enter starting vertex for traversals: ";
    cin >> start_sdm;

    g_sdm.BFS_sdm(start_sdm);
    g_sdm.DFS_sdm(start_sdm);

    return 0;
}
```

## Output
![alt text](image.png)
Sample output from running the program:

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

Adjacency List:
0: 1 4
1: 0 2 3 4
2: 1 3
3: 1 2
4: 0 1

Enter starting vertex for traversals: 0
BFS Traversal: 0 1 4 2 3
DFS Traversal: 0 4 1 3 2
```

## Conclusion

This program demonstrates the fundamental concepts of graph representation and traversal algorithms using an adjacency list, which is efficient for sparse graphs. BFS explores the graph level by level, ideal for shortest path problems, while DFS explores deeply, useful for topological sorting and cycle detection. The iterative implementations ensure efficiency and avoid recursion limits for large graphs. This serves as a foundation for understanding graph algorithms and their applications in computer science.
