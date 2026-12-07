
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n = 8;

    vector<vector<int>> adj(n);

    // A=0, B=1, C=2, D=3,
    // E=4, F=5, G=6, H=7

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

    queue<int> q;
    vector<bool> visited(n, false);

    q.push(0);
    visited[0] = true;

    cout << "BFS Traversal: ";

    while(!q.empty()) {
        int node = q.front();
        q.pop();

        cout << char('A' + node) << " ";

        for(int neighbour : adj[node]) {
            if(!visited[neighbour]) {
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }

    return 0;
}
