
#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;

void DFS(int node) {

    visited[node] = true;

    cout << char('A' + node) << " ";

    for(int neighbour : adj[node]) {

        if(!visited[neighbour]) {
            DFS(neighbour);
        }
    }
}

int main() {

    int n = 8;

    adj.resize(n);
    visited.resize(n, false);

    int edges[][2] = {
        {0,1}, {0,2}, {0,3},
        {1,3}, {1,7},
        {2,3}, {2,4},
        {3,4}, {3,5},
        {4,6}, {6,7}
    };

    int m = 11;

    for(int i = 0; i < m; i++) {

        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "DFS Traversal: ";

    DFS(0);

    return 0;
}
