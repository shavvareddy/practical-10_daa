#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to represent a weighted edge
struct Edge {
    int u, v, weight;
    
    // Sort edges in ascending order by weight
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// Disjoint Set Union (Union-Find) with Path Compression and Union by Rank
class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]); // Path compression
    }

    bool unite(int u, int v) {
        int rootU = find(u);
        int rootV = find(v);
        
        if (rootU != rootV) {
            // Union by rank
            if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
            return true; // Edge successfully added without forming a cycle
        }
        return false; // Cycle detected
    }
};

void kruskalMST(int V, vector<Edge>& edges) {
    // 1. Sort all edges by weight
    sort(edges.begin(), edges.end());

    DSU dsu(V);
    vector<Edge> mst;
    int totalWeight = 0;

    // 2. Iterate through sorted edges and pick the smallest valid ones
    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            mst.push_back(edge);
            totalWeight += edge.weight;
            
            // Optional optimization: stop once V - 1 edges are included
            if (mst.size() == V - 1) break;
        }
    }

    // Output the result
    cout << "Edges in the Minimum Spanning Tree:\n";
    for (const auto& edge : mst) {
        cout << edge.u << " -- " << edge.v << " == " << edge.weight << "\n";
    }
    cout << "Total MST Weight: " << totalWeight << "\n";
}

int main() {
    int V = 4; // Number of vertices (0 to 3)
    vector<Edge> edges = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    kruskalMST(V, edges);

    return 0;
}
