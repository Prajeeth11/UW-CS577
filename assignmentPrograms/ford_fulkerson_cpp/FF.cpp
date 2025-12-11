#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

class Graph {
private:
    int n; // number of vertices
    vector<vector<int>> residual; // residual graph

    // BFS to find augmenting path from source to sink
    bool bfs(int source, int sink, vector<int>& parent) {
        vector<bool> visited(n + 1, false);
        queue<int> q;
        
        q.push(source);
        visited[source] = true;
        parent[source] = -1;
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            
            for (int v = 1; v <= n; v++) {
                if (!visited[v] && residual[u][v] > 0) {
                    q.push(v);
                    parent[v] = u;
                    visited[v] = true;
                }
            }
        }
        
        return visited[sink];
    }

public:
    Graph(int vertices) : n(vertices) {
        // Initialize residual graph with n+1 vertices (1-based indexing)
        residual.resize(n + 1, vector<int>(n + 1, 0));
    }
    
    // Add edge with capacity from u to v
    void addEdge(int u, int v, int capacity) {
        residual[u][v] += capacity;  // Add to existing capacity for parallel edges
    }
    
    int maxFlow(int source, int sink) {
        vector<int> parent(n + 1);
        int max_flow = 0;
        
        // While there is an augmenting path from source to sink
        while (bfs(source, sink, parent)) {
            // Find minimum residual capacity along the path
            int path_flow = numeric_limits<int>::max();
            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];
                path_flow = min(path_flow, residual[u][v]);
            }
            
            // Update residual capacities
            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];
                residual[u][v] -= path_flow; // Forward edge
                residual[v][u] += path_flow; // Reverse edge
            }
            
            max_flow += path_flow;
        }
        
        return max_flow;
    }
};

int main() {
    int num_instances;
    cin >> num_instances;
    
    while (num_instances--) {
        int n, m;
        cin >> n >> m;
        
        Graph g(n);
        
        // Read edges
        for (int i = 0; i < m; i++) {
            int u, v, c;
            cin >> u >> v >> c;
            g.addEdge(u, v, c);
        }
        
        cout << g.maxFlow(1, n) << endl;
    }
    
    return 0;
}
