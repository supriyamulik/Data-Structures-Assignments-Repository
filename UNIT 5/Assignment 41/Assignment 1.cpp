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
