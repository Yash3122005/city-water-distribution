#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>
#include <unordered_map>
#include <iomanip>
#include "graph.h"

using namespace std;

void printMenu() {
    cout << "\n========================================\n";
    cout << "   City Water Distribution Simulation   \n";
    cout << "========================================\n";
    cout << "1. Add Water Source / Junction\n";
    cout << "2. Add Pipeline (Edge)\n";
    cout << "3. Find Shortest Path (Dijkstra)\n";
    cout << "4. BFS Traversal from Source\n";
    cout << "5. DFS Traversal from Source\n";
    cout << "6. Display Network\n";
    cout << "7. Run Demo (Pre-loaded City)\n";
    cout << "0. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    Graph g;
    int choice;

    cout << "\nWelcome to City Water Distribution Simulation\n";
    cout << "This system models water supply networks using graph data structures.\n";

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: {
                int id;
                string name;
                cout << "Enter node ID: ";
                cin >> id;
                cout << "Enter location name: ";
                cin.ignore();
                getline(cin, name);
                g.addNode(id, name);
                cout << "Node '" << name << "' added.\n";
                break;
            }
            case 2: {
                int u, v, capacity;
                cout << "Enter source node ID: ";
                cin >> u;
                cout << "Enter destination node ID: ";
                cin >> v;
                cout << "Enter pipeline capacity (units/hr): ";
                cin >> capacity;
                g.addEdge(u, v, capacity);
                cout << "Pipeline added.\n";
                break;
            }
            case 3: {
                int src, dest;
                cout << "Enter source node ID: ";
                cin >> src;
                cout << "Enter destination node ID: ";
                cin >> dest;
                g.dijkstra(src, dest);
                break;
            }
            case 4: {
                int src;
                cout << "Enter source node ID: ";
                cin >> src;
                g.bfs(src);
                break;
            }
            case 5: {
                int src;
                cout << "Enter source node ID: ";
                cin >> src;
                g.dfs(src);
                break;
            }
            case 6:
                g.displayNetwork();
                break;
            case 7:
                g.loadDemoCity();
                cout << "\nDemo city loaded! (6 nodes, 8 pipelines)\n";
                g.displayNetwork();
                cout << "\nRunning Dijkstra from Reservoir (0) to Zone D (4)...\n";
                g.dijkstra(0, 4);
                cout << "\nBFS from Reservoir (0):\n";
                g.bfs(0);
                break;
            case 0:
                cout << "Exiting simulation. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}