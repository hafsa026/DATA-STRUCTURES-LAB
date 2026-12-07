
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int main() {

    int n = 8;

    vector<vector<pair<int, int>>> adj(n);

    // {vertex, weight}

    int edges[][3] = {
        {0,1,1},   // A-B
        {0,2,2},   // A-C
        {0,3,3},   // A-D
        {1,3,5},   // B-D
        {1,7,12},  // B-H
        {2,3,2},   // C-D
        {2,4,4},   // C-E
        {3,4,1},   // D-E
        {3,5,1},   // D-F
        {4,6,6},   // E-G
        {6,7,2}    // G-H
    };

    int m = 11;

    for(int i = 0; i < m; i++) {

        int u = edges[i][0];
        int v = edges[i][1];
        int w = edges[i][2];

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> dist(n, INT_MAX);

    // Min Heap
    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    // Source vertex A
    dist[0] = 0;
    pq.push({0, 0});

    while(!pq.empty()) {

        int distance = pq.top().first;
        int node = pq.top().second;

        pq.pop();

        if(distance > dist[node])
            continue;

        for(auto edge : adj[node]) {

            int neighbour = edge.first;
            int weight = edge.second;

            if(dist[node] + weight < dist[neighbour]) {

                dist[neighbour] = dist[node] + weight;

                pq.push({
                    dist[neighbour],
                    neighbour
                });
            }
        }
    }

    cout << "Shortest Distances from A:\n";

    for(int i = 0; i < n; i++) {

        cout << char('A' + i)
             << " = " << dist[i] << endl;
    }

    return 0;
}
