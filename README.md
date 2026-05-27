# 🏙️ City Water Distribution Simulation (C++)

A console-based simulation system that models urban water supply networks using **graph data structures**. The system uses traversal and shortest path algorithms to simulate efficient water distribution across a city.

---

## 📌 Features

- **Graph-based network modeling** — nodes represent reservoirs, pumping stations, and zones; edges represent pipelines with capacities
- **Dijkstra's Algorithm** — finds the shortest/most efficient water distribution path between any two points
- **BFS Traversal** — simulates water flow level-by-level from a source (breadth-first)
- **DFS Traversal** — simulates pipeline depth exploration from a source
- **Interactive CLI** — add nodes/edges dynamically or load a pre-built demo city
- **Network Visualization** — prints adjacency list with capacity information

---

## 🗂️ Project Structure

```
city-water-distribution/
├── src/
│   ├── main.cpp       # Entry point & CLI menu
│   └── graph.h        # Graph class (nodes, edges, algorithms)
├── Makefile
└── README.md
```

---

## ⚙️ How to Run

### Prerequisites
- g++ (C++17 or higher)
- Make (optional)

### Compile & Run

```bash
# Using Makefile
make
./water_sim

# Or manually
g++ -std=c++17 -o water_sim src/main.cpp
./water_sim
```

### Quick Demo
Select **option 7** in the menu to load a pre-built city with:
- 6 nodes (Main Reservoir, Pumping Station, 4 zones)
- 8 pipelines with varying capacities
- Auto-runs Dijkstra + BFS for demonstration

---

## 🧠 Algorithms Used

| Algorithm | Use Case | Complexity |
|-----------|----------|------------|
| Dijkstra's | Shortest distribution path | O((V + E) log V) |
| BFS | Level-order water flow | O(V + E) |
| DFS | Deep pipeline exploration | O(V + E) |

---

## 📊 Sample Output

```
[Dijkstra] Shortest path from Main Reservoir to Zone D - South:
  Main Reservoir --> Zone C - West --> Zone D - South
  Total pipeline cost: 105 units

[BFS] Water flow traversal from Main Reservoir:
  -> Main Reservoir (ID: 0)
  -> Pumping Station (ID: 1)
  -> Zone C - West (ID: 5)
  ...
```

---

## 👨‍💻 About

Built as part of summer training at Bharati Vidyapeeth's College of Engineering.  
A team project focused on applying graph theory concepts to a real-world infrastructure problem.

**Team size:** 2  
**Language:** C++17
