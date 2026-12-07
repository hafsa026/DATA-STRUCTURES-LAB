
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    int n = 8;

    vector<vector<int>> adj(n);
    vector<int> indegree(n, 0);

    // Directed edges
    // A=0, B=1, C=2, D=3
    // E=4, F=5, G=6, H=7

    int edges[][2] = {
        {0,1},  // A -> B
        {1,3},  // B -> D
        {0,3},  // A -> D
        {0,2},  // A -> C
        {3,4},  // D -> E
        {3,5},  // D -> F
        {3,2},  // D -> C
        {4,2},  // E -> C
        {4,6},  // E -> G
        {1,7},  // B -> H
        {7,6}   // H -> G
    };

    int m = 11;

    // Build adjacency list and calculate indegree
    for(int i = 0; i < m; i++) {

        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);

        indegree[v]++;
    }

    // Create queue
    queue<int> q;

    // Insert vertices having indegree 0
    for(int i = 0; i < n; i++) {

        if(indegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> result;

    // Kahn's Algorithm
    while(!q.empty()) {

        int node = q.front();
        q.pop();

        result.push_back(node);

        cout << char('A' + node) << " ";

        for(int neighbour : adj[node]) {

            indegree[neighbour]--;

            if(indegree[neighbour] == 0) {
                q.push(neighbour);
            }
        }
    }

    // Check for cycle
    if(result.size() != n) {

        cout << "\nGraph contains a cycle.";
        cout << "\nTopological sorting not possible.";

    } else {

        cout << "\nTopological sorting completed successfully.";
    }

    return 0;
}
