# 💧 AquaGrid

### Intelligent Water Distribution and Shortage Management System

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?logo=cplusplus&logoColor=white)
![DSA](https://img.shields.io/badge/Focus-Data%20Structures%20%26%20Algorithms-0A9396)
![Interface](https://img.shields.io/badge/Interface-Console-555555)

AquaGrid is a C++ console application that models a water network as a directed graph. It manages supply sources, storage units and demand areas, finds another route when a pipeline fails, and uses Max Flow to share limited water by priority without exceeding pipeline capacity.

## ✨ Features

| Module | What it does |
|---|---|
| **Network Management** | Add and search nodes, connect them with pipelines, display the network |
| **Demand Management** | Record daily demand and priority for each demand area |
| **Connectivity Analysis** | Find every node reachable from a chosen node through active pipelines |
| **Failure Management** | Mark pipelines as failed, find the shortest alternate route, restore them |
| **Water Allocation** | Allocate water through active pipelines within their capacity, serving Critical, High, Medium and Low demands in order, then show the flow plan and shortages |

## 🧠 Data Structures and Algorithms

| Concept | Used for |
|---|---|
| Graph (adjacency list) | Representing the water network |
| Breadth-First Search | Connectivity analysis and finding augmenting paths |
| Max Flow (Edmonds-Karp) | Capacity-aware water allocation |
| Adjacency matrix (residual graph) | Tracking remaining pipeline capacity |
| Dijkstra’s algorithm | Shortest alternate route by distance |
| Binary min-heap (priority queue) | Choosing which demand to serve first |
| Queue, linked list, arrays | BFS traversal, pipeline and record storage |

## 🚀 Getting Started

You need a C++ compiler that supports C++11 or later.

```bash
git clone https://github.com/alveenanaz-ctrl/AquaGrid-Water-Distribution-System.git
cd AquaGrid-Water-Distribution-System
g++ -std=c++11 main.cpp -o aquagrid
./aquagrid          # Windows: aquagrid.exe
```

Compile only `main.cpp`, because it includes the other source files.

## 🖥️ Example

Network: `Dam → Town` (2 km), `Dam → Tank` (3 km), `Tank → Town` (4 km).
When the direct pipeline fails:

```text
Pipeline 10 has failed!

Searching for alternate route...

Alternate Shortest Route: Dam -> Tank -> Town
Total Distance: 7
```

## 🚰 How Water Allocation Works

1. The available water is shared among all `Supply Source` nodes.
2. Only active pipelines are used, and none carries more than its capacity.
3. A priority queue picks the most critical demand first.
4. Edmonds-Karp sends water along paths until that demand is met or no path is left.
5. Water already sent can be rerouted to serve another area, without reducing earlier allocations.

Example: `Dam → Town` (500 L), `Dam → Tank` (300 L), `Tank → Town` (400 L), with Town needing 700 L and 1000 L available:

```text
----- Water Flow Plan -----
Dam -> Tank: 200 / 300 Litres
Dam -> Town: 500 / 500 Litres
Tank -> Town: 200 / 400 Litres
Total Water Allocated: 700
```

## 📁 Project Structure

```text
├── main.cpp               # Menus and program entry
├── Graph.cpp              # Nodes, pipelines, adjacency list
├── WaterDemand.cpp        # Demand records and summaries
├── Connectivity.cpp       # BFS and Dijkstra
├── FailureSimulator.cpp   # Pipeline failure and restore
└── WaterAllocation.cpp    # Priority queue and Max Flow allocation
```

## 📝 Notes

- Node type must be typed exactly as `Demand Area` to accept demand records.
- Pipeline capacity and demand are treated as litres per day.
- Areas with equal priority are not guaranteed an equal share.
- Data is kept in memory and is cleared when the program exits.
- Enter numbers where numbers are asked for.

## 🔭 Future Improvements

- Fair sharing between areas with equal priority
- Save and load network data from files
- Stronger input validation
- Split code into header and source files

## 👩‍💻 Author

**Alveena Naz**, Software Engineering student at COMSATS University Islamabad 
[LinkedIn](https://linkedin.com/in/alveena-naz-34293b27a) · [GitHub](https://github.com/alveenanaz-ctrl)