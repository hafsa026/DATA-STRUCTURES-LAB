#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// Structure to represent an edge (a connection between two buildings)
struct Edge {
    int src, dest, weight;
};

// Structure to represent a subset for Union-Find (to detect cycles)
struct Subset {
    int parent;
    int rank;
};

// Function to find the set of an element using Path Compression
int find(vector<Subset>& subsets, int i) {
    if (subsets[i].parent != i)
        subsets[i].parent = find(subsets, subsets[i].parent);
    return subsets[i].parent;
}

// Function to union two sets using Union by Rank
void Union(vector<Subset>& subsets, int x, int y) {
    int xroot = find(subsets, x);
    int yroot = find(subsets, y);

    if (subsets[xroot].rank < subsets[yroot].rank)
        subsets[xroot].parent = yroot;
    else if (subsets[xroot].rank > subsets[yroot].rank)
        subsets[yroot].parent = xroot;
    else {
        subsets[yroot].parent = xroot;
        subsets[xroot].rank++;
    }
}

// Compare function used to sort edges by weight (cost) ascending
bool compareEdges(Edge a, Edge b) {
    return a.weight < b.weight;
}

// Main function to find the Minimum Spanning Tree
void kruskalMST(vector<Edge>& edges, int V, vector<string>& buildingNames) {
    // Vector to store the final result (the MST)
    vector<Edge> result; 

    // Step 1: Sort all edges in non-decreasing order of their weight
    sort(edges.begin(), edges.end(), compareEdges);

    // Allocate memory for creating V subsets
    vector<Subset> subsets(V);
    for (int v = 0; v < V; ++v) {
        subsets[v].parent = v;
        subsets[v].rank = 0;
    }

    int e = 0; // Index variable used for result[]
    int i = 0; // Index variable used for sorted edges

    // Step 2: Pick the smallest edge. Check if it forms a cycle.
    // Number of edges to be taken is equal to V-1
    while (e < V - 1 && i < edges.size()) {
        Edge next_edge = edges[i++];

        int x = find(subsets, next_edge.src);
        int y = find(subsets, next_edge.dest);

        // If including this edge doesn't cause a cycle, include it in result
        if (x != y) {
            result.push_back(next_edge);
            Union(subsets, x, y);
            e++;
        }
    }

    // Step 3: Print the results
    cout << "\n==================================================\n";
    cout << "      OPTIMAL NETWORK CABLING LAYOUT (MST)        \n";
    cout << "==================================================\n";
    
    int minimumCost = 0;
    for (auto edge : result) {
        cout << "Lay cable from [" << buildingNames[edge.src] 
             << "] to [" << buildingNames[edge.dest] 
             << "] \t Cost: $" << edge.weight << "k\n";
        minimumCost += edge.weight;
    }
    
    cout << "--------------------------------------------------\n";
    cout << "Total Minimum Cost to connect all buildings: $" << minimumCost << "k\n";
    cout << "==================================================\n";
}

int main() {
    // Number of buildings on campus
    int V = 6; 
    
    // Names of the buildings for easy understanding
    vector<string> buildings = {
        "Server Room",   // 0
        "Admin Block",   // 1
        "Library",       // 2
        "Cafeteria",     // 3
        "Hostel",        // 4
        "Sports Complex" // 5
    };

    // Project Data: List of possible cable connections and their costs
    vector<Edge> edges = {
        {0, 1, 4},  // Server Room to Admin Block costs 4k
        {0, 2, 3},  // Server Room to Library costs 3k
        {1, 2, 1},  // Admin Block to Library costs 1k
        {1, 3, 2},  // Admin Block to Cafeteria costs 2k
        {2, 3, 4},  // Library to Cafeteria costs 4k
        {2, 4, 5},  // Library to Hostel costs 5k
        {3, 4, 7},  // Cafeteria to Hostel costs 7k
        {4, 5, 6},  // Hostel to Sports Complex costs 6k
        {3, 5, 8}   // Cafeteria to Sports Complex costs 8k
    };

    cout << "Project: Campus Network Cabling Optimization\n";
    cout << "Calculating the Minimum Spanning Tree...\n";

    // Run the algorithm
    kruskalMST(edges, V, buildings);

    return 0;
}