#pragma once
#include <iostream>
#include "Graph.cpp"
using namespace std;
#include "Connectivity.cpp"
class FailureSimulator
{
public:
    // Simulate pipeline failure
    void simulateFailure(Graph &graph, ConnectivityAnalyzer& analyzer, int pipelineID)
    {
        Pipeline pipeline;
        if (!graph.getPipelineByID(pipelineID, pipeline))
        {
            cout << "\nPipeline not found!\n";
            return;
        }
        if (!pipeline.isActive)
        {
            cout << "\nPipeline is already inactive!\n";
            return;
        }
        // Deactivate failed pipeline
        graph.setPipelineStatus(pipelineID, false);
        cout << "\nPipeline " << pipelineID << " has failed!\n";
         cout << "\nSearching for alternate route...\n";

        // Find alternate shortest route
        analyzer.Dijkstra(graph,pipeline.sourceNodeID,pipeline.destinationNodeID );
    }

    // Restore pipeline
    void restorePipeline(Graph &graph, int pipelineID)
    {
        Pipeline pipeline;
        if (!graph.getPipelineByID(pipelineID, pipeline))
        {
            cout << "\nPipeline not found!\n";
            return;
        }
        if (pipeline.isActive)
        {
            cout << "\nPipeline is already active!\n";
            return;
        }
        graph.setPipelineStatus(pipelineID, true);
        cout << "\nPipeline " << pipelineID << " has been restored!\n";
    }
};
