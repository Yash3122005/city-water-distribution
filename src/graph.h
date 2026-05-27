#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <climits>
#include <string>
#include <unordered_map>
#include <iomanip>
#include <algorithm>
#include <utility>

using namespace std;

struct Edge {
    int dest;
    int capacity;
};

struct Node {
    int id;
    string name;
    vector<Edge> adj;

    Node() : id(-1), name("") {}
    Node(int i, const string& n) : id(i), name(n) {}
};

class Graph {
private:
    unordered_map<int, Node> nodes;

    void dfsHelper(int nodeId, unordered_map<int, bool>& visited) {
        visited[nodeId] = true;
        cout << "  -> " << nodes[nodeId].name << " (ID: " << nodeId << ")\n";
        for (int i = 0; i < (int)nodes[nodeId].adj.size(); i++) {
            int neighbor = nodes[nodeId].adj[i].dest;
            if (!visited[neighbor]) {
                dfsHelper(neighbor, visited);
            }
        }
    }

public:
    void addNode(int id, const string& name) {
        nodes[id] = Node(id, name);
    }

    void addEdge(int u, int v, int capacity) {
        Edge e1; e1.dest = v; e1.capacity = capacity;
        Edge e2; e2.dest = u; e2.capacity = capacity;
        nodes[u].adj.push_back(e1);
        nodes[v].adj.push_back(e2);
    }

    void dijkstra(int src, int dest) {
        if (nodes.find(src) == nodes.end() || nodes.find(dest) == nodes.end()) {
            cout << "Invalid node IDs.\n";
            return;
        }

        unordered_map<int, int> dist;
        unordered_map<int, int> parent;

        for (unordered_map<int, Node>::iterator it = nodes.begin(); it != nodes.end(); ++it) {
            dist[it->first] = INT_MAX;
            parent[it->first] = -1;
        }
        dist[src] = 0;

        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        pq.push(make_pair(0, src));

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;

            vector<Edge>& edges = nodes[u].adj;
            for (int i = 0; i < (int)edges.size(); i++) {
                int v = edges[i].dest;
                int w = edges[i].capacity;
                if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }

        if (dist[dest] == INT_MAX) {
            cout << "No path found from " << nodes[src].name << " to " << nodes[dest].name << ".\n";
            return;
        }

        vector<int> path;
        for (int cur = dest; cur != -1; cur = parent[cur])
            path.push_back(cur);
        reverse(path.begin(), path.end());

        cout << "\n[Dijkstra] Shortest path from " << nodes[src].name
             << " to " << nodes[dest].name << ":\n  ";
        for (int i = 0; i < (int)path.size(); i++) {
            cout << nodes[path[i]].name;
            if (i < (int)path.size() - 1) cout << " --> ";
        }
        cout << "\n  Total pipeline cost: " << dist[dest] << " units\n";
    }

    void bfs(int src) {
        if (nodes.find(src) == nodes.end()) {
            cout << "Invalid node ID.\n"; return;
        }
        unordered_map<int, bool> visited;
        queue<int> q;
        q.push(src);
        visited[src] = true;

        cout << "\n[BFS] Water flow traversal from " << nodes[src].name << ":\n";
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            cout << "  -> " << nodes[cur].name << " (ID: " << cur << ")\n";
            vector<Edge>& edges = nodes[cur].adj;
            for (int i = 0; i < (int)edges.size(); i++) {
                int neighbor = edges[i].dest;
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
    }

    void dfs(int src) {
        if (nodes.find(src) == nodes.end()) {
            cout << "Invalid node ID.\n"; return;
        }
        unordered_map<int, bool> visited;
        cout << "\n[DFS] Pipeline depth traversal from " << nodes[src].name << ":\n";
        dfsHelper(src, visited);
    }

    void displayNetwork() {
        cout << "\n========== Water Distribution Network ==========\n";
        cout << left << setw(5) << "ID" << setw(20) << "Location" << "Connections\n";
        cout << string(50, '-') << "\n";
        for (unordered_map<int, Node>::iterator it = nodes.begin(); it != nodes.end(); ++it) {
            Node& node = it->second;
            cout << setw(5) << node.id << setw(20) << node.name;
            for (int i = 0; i < (int)node.adj.size(); i++) {
                cout << nodes[node.adj[i].dest].name << "(" << node.adj[i].capacity << ")";
                if (i < (int)node.adj.size() - 1) cout << ", ";
            }
            cout << "\n";
        }
    }

    void loadDemoCity() {
        addNode(0, "Main Reservoir");
        addNode(1, "Pumping Station");
        addNode(2, "Zone A - North");
        addNode(3, "Zone B - East");
        addNode(4, "Zone D - South");
        addNode(5, "Zone C - West");

        addEdge(0, 1, 100);
        addEdge(1, 2, 60);
        addEdge(1, 3, 50);
        addEdge(2, 3, 30);
        addEdge(2, 5, 40);
        addEdge(3, 4, 45);
        addEdge(5, 4, 35);
        addEdge(0, 5, 70);
    }
};

#endif