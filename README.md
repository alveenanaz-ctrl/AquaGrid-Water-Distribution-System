# 💧 AquaGrid

### Intelligent Water Distribution and Shortage Management System

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?logo=cplusplus&logoColor=white)
![DSA](https://img.shields.io/badge/Focus-Data%20Structures%20%26%20Algorithms-0A9396)
![Interface](https://img.shields.io/badge/Interface-Console-555555)

AquaGrid is a C++ console application that models a water network as a directed graph. It manages supply sources, storage units and demand areas, finds another route when a pipeline fails, and shares limited water by priority.

## ✨ Features

| Module | What it does |
|---|---|
| **Network Management** | Add and search nodes, connect them with pipelines, display the network |
| **Demand Management** | Record daily demand and priority for each demand area |
| **Connectivity Analysis** | Find every node reachable from a chosen node through active pipelines |
| **Failure Management** | Mark pipelines as failed, find the shortest alternate route, restore them |
| **Water Allocation** | Serve Critical, High, Medium and Low demands in order and report shortages |

## 🧠 Data Structures and Algorithms

| Concept | Used for |
|---|---|
| Graph (adjacency list) | Representing the water network |
| Breadth-First Search | Connectivity analysis |
| Dijkstra’s algorithm | Shortest alternate route by distance |
| Binary min-heap (priority queue) | Priority-based allocation |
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

## 📁 Project Structure

```text
├── main.cpp               # Menus and program entry
├── Graph.cpp              # Nodes, pipelines, adjacency list
├── WaterDemand.cpp        # Demand records and summaries
├── Connectivity.cpp       # BFS and Dijkstra
├── FailureSimulator.cpp   # Pipeline failure and restore
└── WaterAllocation.cpp    # Priority queue and allocation
```

## 📝 Notes

- Node type must be typed exactly as `Demand Area` to accept demand records.
- Data is kept in memory and is cleared when the program exits.
- Enter numbers where numbers are asked for.

## 🔭 Future Improvements

- Respect pipeline capacity and connectivity during allocation
- Save and load network data from files
- Stronger input validation
- Split code into header and source files

## 👩‍💻 Author

**Alveena Naz**, Software Engineering student at COMSATS University Islamabad 
[LinkedIn](https://linkedin.com/in/alveena-naz-34293b27a) · [GitHub](https://github.com/alveenanaz-ctrl)
