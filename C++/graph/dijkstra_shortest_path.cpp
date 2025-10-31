#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

class Graph {
private:
    int V;  // Number of vertices
    vector<vector<pair<int, int>>> adj;  // Adjacency list: {destination, weight}
    
public:
    Graph(int vertices) : V(vertices) {
        adj.resize(V);
    }
    
    void addEdge(int u, int v, int weight) {
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});  // For undirected graph
    }
    
    vector<int> dijkstra(int src) {
        // Min-heap priority queue: {distance, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        vector<int> dist(V, INT_MAX);
        vector<int> parent(V, -1);
        
        dist[src] = 0;
        pq.push({0, src});
        
        while (!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();
            
            // Skip if we've already found a better path
            if (d > dist[u]) continue;
            
            // Check all neighbors
            for (auto& edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;
                
                // Relaxation step
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
        
        return dist;
    }
    
    void printPath(int src, int dest, const vector<int>& dist) {
        if (dist[dest] == INT_MAX) {
            cout << "No path exists from " << src << " to " << dest << endl;
            return;
        }
        
        // Reconstruct path using parent array
        vector<int> path;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        vector<int> parent(V, -1);
        vector<int> tempDist(V, INT_MAX);
        
        tempDist[src] = 0;
        pq.push({0, src});
        
        while (!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();
            
            if (d > tempDist[u]) continue;
            
            for (auto& edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;
                
                if (tempDist[u] + weight < tempDist[v]) {
                    tempDist[v] = tempDist[u] + weight;
                    parent[v] = u;
                    pq.push({tempDist[v], v});
                }
            }
        }
        
        // Build path
        int curr = dest;
        while (curr != -1) {
            path.push_back(curr);
            curr = parent[curr];
        }
        reverse(path.begin(), path.end());
        
        cout << "Shortest path from " << src << " to " << dest << ": ";
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << " (Distance: " << dist[dest] << ")" << endl;
    }
    
    void printAllDistances(int src, const vector<int>& dist) {
        cout << "\nShortest distances from vertex " << src << ":\n";
        for (int i = 0; i < V; i++) {
            cout << "Vertex " << i << ": ";
            if (dist[i] == INT_MAX) {
                cout << "INF" << endl;
            } else {
                cout << dist[i] << endl;
            }
        }
    }
};

int main() {
    // Create graph with 6 vertices
    Graph g(6);
    
    // Add edges (u, v, weight)
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 2);
    g.addEdge(2, 3, 4);
    g.addEdge(3, 4, 2);
    g.addEdge(4, 5, 6);
    g.addEdge(2, 5, 5);
    
    int source = 0;
    vector<int> distances = g.dijkstra(source);
    
    // Print all shortest distances
    g.printAllDistances(source, distances);
    
    // Print specific paths
    cout << endl;
    g.printPath(0, 4, distances);
    g.printPath(0, 5, distances);
    g.printPath(0, 3, distances);
    
    return 0;
}
