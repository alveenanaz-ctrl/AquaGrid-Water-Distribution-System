#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include "Graph.cpp"
#include<list> 
using namespace std;

class ConnectivityAnalyzer
{
public:
    // BFS Traversal
    void BFS(Graph &graph, int sourceNodeID)
    {
        int source = graph.getNodeIndex(sourceNodeID);
        if (source == -1)
        {
            cout << "Node not found!";
            return;
        }
        vector<bool> visited(graph.getTotalNodes(), false);
        queue<int> q;
        visited[source] = true;
        q.push(source);
        cout << "\nAreas Receiving Water: ";
        while (!q.empty())
        {
            int current = q.front();
            q.pop();
            Node* node = graph.getNodeAt(current);
            cout << node->name << " ";
            list<Pipeline>* pipelines = graph.getOutgoingPipelines(node->nodeID);
            for (Pipeline p : *pipelines)
            {
                if (p.isActive)
                {
                    int next = graph.getNodeIndex(p.destinationNodeID);  //index
                    if (next != -1 && !visited[next])
                    {
                        visited[next] = true;
                        q.push(next);
                    }
                }
            }
        }
    }


void Dijkstra(Graph &graph, int sourceNodeID, int destinationNodeID)
{
    int total = graph.getTotalNodes();

    int source = graph.getNodeIndex(sourceNodeID);
    int destination = graph.getNodeIndex(destinationNodeID);
    if (source == -1 || destination == -1)
    {
        cout << "\nInvalid Node ID!\n";
        return;
    }

    double distance[100];
    bool visited[100] = {false};
    int parent[100];

    // Initialize arrays
    for (int i = 0; i < total; i++)
    {
        distance[i] = 999999;
        parent[i] = -1;
    }

    distance[source] = 0;

    // Dijkstra Algorithm
    for (int i = 0; i < total; i++)
    {
        int current = -1;
        double minimum = 999999;

        // Find minimum distance unvisited node
        for (int j = 0; j < total; j++)
        {
            if (!visited[j] && distance[j] < minimum)
            {
                minimum = distance[j];
                current = j;
            }
        }

        if (current == -1)
            break;

        visited[current] = true;

        if (current == destination)
            break;

        Node* node = graph.getNodeAt(current);

        list<Pipeline>* pipelines =
            graph.getOutgoingPipelines(node->nodeID);

        for (Pipeline p : *pipelines)
        {
            if (p.isActive)
            {
                int next = graph.getNodeIndex(p.destinationNodeID);

                if (next != -1 && !visited[next])
                {
                    double newDistance =
                        distance[current] + p.distance;

                    if (newDistance < distance[next])
                    {
                        distance[next] = newDistance;
                        parent[next] = current;
                    }
                }
            }
        }
    }

    // Check if destination is reachable
    if (distance[destination] == 999999)
    {
        cout << "\nNo alternate route available!\n";
        return;
    }

    // Reconstruct shortest path
    int path[100];
    int count = 0;

    int current = destination;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    cout << "\nAlternate Shortest Route: ";

    for (int i = count - 1; i >= 0; i--)
    {
        Node* node = graph.getNodeAt(path[i]);

        cout << node->name;

        if (i > 0)
            cout << " -> ";
    }
    cout << "\nTotal Distance: "
         << distance[destination] << endl;
}

};