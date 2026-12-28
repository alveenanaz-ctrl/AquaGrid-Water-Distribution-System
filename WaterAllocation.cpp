#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include "WaterDemand.cpp"
using namespace std;
// Priority Queue using Binary Min Heap
class PriorityQueue
{
    static const int MAX_DEMANDS = 100;
    DemandRecord heap[MAX_DEMANDS];
    int size;
public:
    PriorityQueue()
    {
        size = 0;
    }
    bool isEmpty()
    {
        return size == 0;
    }
    // Insert demand according to priority//TC (log n)
    void push(DemandRecord demand)
    {
        if (size == MAX_DEMANDS)
        {
            return;
        }
        int child = size;
        heap[size] = demand;
        size++;
        while (child > 0 && heap[child].priority < heap[(child - 1) / 2].priority)
        {
            swap(heap[child], heap[(child - 1) / 2]);
            child = (child - 1) / 2;
        }
    
    }
    // Remove highest priority demand
    bool pop(DemandRecord &demand)
    {
        if (isEmpty())
        {
            return false;
        }
        demand = heap[0];
        heap[0] = heap[size - 1];
        size--;
        int parent = 0;
        while (true)
        {
            int left = 2 * parent + 1;
            int right = 2 * parent + 2;
            int smallest = parent;

            if (left < size &&
                heap[left].priority < heap[smallest].priority)
            {
                smallest = left;
            }
            if (right < size &&
                heap[right].priority < heap[smallest].priority)
            {
                smallest = right;
            }
            if (smallest == parent)
            {
                break;
            }
            swap(heap[parent], heap[smallest]);
            parent = smallest;
        }
        return true;
    }
};
// Water Allocation using Max Flow (Edmonds-Karp)
class WaterAllocation
{
    // Pushes water from source to sink until no path is left
    double maxFlow(vector<vector<double>> &residual, int source, int sink)
    {
        int n = residual.size();
        double total = 0;
        while (true)
        {
            // BFS finds the augmenting path with the fewest pipelines
            vector<int> parent(n, -1);
            queue<int> q;
            q.push(source);
            parent[source] = source;
            while (!q.empty() && parent[sink] == -1)
            {
                int u = q.front();
                q.pop();
                for (int v = 0; v < n; v++)
                {
                    if (parent[v] == -1 && residual[u][v] > 1e-9)
                    {
                        parent[v] = u;
                        q.push(v);
                    }
                }
            }
            if (parent[sink] == -1)
            {
                return total;
            }
            // Smallest remaining capacity on the path
            double flow = residual[parent[sink]][sink];
            for (int v = sink; v != source; v = parent[v])
            {
                flow = min(flow, residual[parent[v]][v]);
            }
            // Update forward and reverse residual capacities
            for (int v = sink; v != source; v = parent[v])
            {
                residual[parent[v]][v] -= flow;
                residual[v][parent[v]] += flow;
            }
            total += flow;
        }
    }
public:
    double allocateWater(Graph &graph, DemandManager &manager, double availableWater)
    {
        if (availableWater < 0)
        {
            cout << "\nAvailable water cannot be negative!\n";
            return -1;
        }
        manager.resetAllocations();

        int n = graph.getTotalNodes();
        int mainSource = n; // limits the total available water
        int sink = n + 1;   // collects the water given to demand areas
        vector<vector<double>> capacity(n + 2, vector<double>(n + 2, 0));

        for (int i = 0; i < n; i++)
        {
            Node *node = graph.getNodeAt(i);
            if (node->type == "Supply Source")
            {
                capacity[mainSource][i] = availableWater;
            }
            for (const Pipeline &p : *graph.getOutgoingPipelines(node->nodeID))
            {
                if (p.isActive && p.capacity > 0)
                {
                    capacity[i][graph.getNodeIndex(p.destinationNodeID)] += p.capacity;
                }
            }
        }

        // One extra node in front so that all sources share the available water
        for (auto &row : capacity) row.push_back(0);
        capacity.push_back(vector<double>(n + 3, 0));
        int start = n + 2;
        capacity[start][mainSource] = availableWater;

        vector<vector<double>> residual = capacity;

        PriorityQueue pq;
        for (int i = 0; i < manager.getTotalRecords(); i++)
        {
            pq.push(*manager.getDemandAt(i));
        }

        double totalAllocated = 0;
        DemandRecord demand;
        // Serve one demand at a time, highest priority first
        while (pq.pop(demand))
        {
            int area = graph.getNodeIndex(demand.areaNodeID);
            residual[area][sink] = demand.dailyDemand;
            double allocated = min(maxFlow(residual, start, sink), demand.dailyDemand);
            manager.updateAllocation(demand.demandID, allocated);
            totalAllocated += allocated;
        }

        cout << "\n----- Water Flow Plan -----\n";
        for (int u = 0; u < n; u++)
        {
            for (int v = 0; v < n; v++)
            {
                double used = capacity[u][v] - residual[u][v];
                if (used > 1e-9)
                {
                    cout << graph.getNodeAt(u)->name << " -> " << graph.getNodeAt(v)->name
                         << ": " << used << " / " << capacity[u][v] << " Litres\n";
                }
            }
        }
        return totalAllocated;
    }
};