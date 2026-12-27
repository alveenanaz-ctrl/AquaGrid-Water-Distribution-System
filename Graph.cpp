#pragma once
#include <iostream>
#include <string>
#include <list>
using namespace std;
class Node {
public:
    int nodeID;
    string name;
    string type;
    string location;
    // Display node information
    void displayNode(){
        cout << "\n----- Node Information -----\n";
        cout << "Node ID: " << nodeID << endl;
        cout << "Name: " << name << endl;
        cout << "Type: " << type << endl;
        cout << "Location: " << location << endl;
    }
};
class Pipeline {
public:
    int pipelineID;
    int sourceNodeID;
    int destinationNodeID;
    double capacity;
    double distance;
    bool isActive;
    // Display pipeline information
    void displayPipeline(){
        cout << "\n----- Pipeline Information -----\n";
        cout << "Pipeline ID: " << pipelineID << endl;
        cout << "Source Node ID: " << sourceNodeID << endl;
        cout << "Destination Node ID: " << destinationNodeID << endl;
        cout << "Capacity: " << capacity << " Litres" << endl;
        cout << "Distance: " << distance << " Km" << endl;
        cout << "Status: "
             << (isActive ? "Active" : "Inactive") << endl;
    }
};

class Graph {
private:
    static const int MAX_NODES = 100;
    Node nodes[MAX_NODES];
    // Adjacency list stores Pipeline objects
    list<Pipeline> adjacencyList[MAX_NODES];
    int totalNodes;
    // Find node index using its ID
    int findNodeIndex(int nodeID){
        for (int i = 0; i < totalNodes; i++) {
            if (nodes[i].nodeID == nodeID) {
                return i;
            }
        }
        return -1;
    }
    // Check whether a pipeline ID already exists // TC (V+E)
    bool pipelineIDExists(int pipelineID){
        for (int i = 0; i < totalNodes; i++) {
            for (Pipeline p : adjacencyList[i]) {
                if (p.pipelineID == pipelineID) {
                    return true;
                }
            }
        }
        return false;
    }
public:
    // Constructor
    Graph() {
        totalNodes = 0;
    }
    // Add a node // TC (V)
    bool addNode(Node& newNode) {
        if (totalNodes >= MAX_NODES) {
            cout << "\nMaximum node limit reached!\n";
            return false;
        }
        if (newNode.nodeID <= 0) {
            cout << "\nInvalid Node ID!\n";
            return false;
        }
        if (findNodeIndex(newNode.nodeID) != -1) {
            cout << "\nNode ID already exists!\n";
            return false;
        }
        nodes[totalNodes] = newNode;
        totalNodes++;
        cout << "\nNode added successfully!\n";
        return true;
    }
    // Search for a node // TC (V)
    bool searchNode(int nodeID){
        int index = findNodeIndex(nodeID);
        if (index == -1) {
            cout << "\nNode not found!\n";
            return false;
        }
        nodes[index].displayNode();
        return true;
    }
    // Add a pipeline using source Node and Pipeline objects // TC (V+E)
    bool addPipeline(Node& source, Pipeline& newPipeline) {
        int sourceIndex = findNodeIndex(source.nodeID);
        int destinationIndex = findNodeIndex(newPipeline.destinationNodeID);
        if (sourceIndex == -1 || destinationIndex == -1) {
            cout << "\nSource or destination node does not exist!\n";
            return false;
        }
        if (source.nodeID != newPipeline.sourceNodeID) {
            cout << "\nPipeline source ID does not match!\n";
            return false;
        }
        if (newPipeline.pipelineID <= 0) {
            cout << "\nInvalid Pipeline ID!\n";
            return false;
        }
        if (newPipeline.sourceNodeID == newPipeline.destinationNodeID) {
            cout << "\nSource and destination cannot be the same!\n";
            return false;
        }
        if (pipelineIDExists(newPipeline.pipelineID)) {
            cout << "\nPipeline ID already exists!\n";
            return false;
        }
        // Store pipeline in source node's adjacency list
        adjacencyList[sourceIndex].push_back(newPipeline);
        return true;
    }
    // Activate or deactivate a pipeline // TC (V+E)
    bool setPipelineStatus(int pipelineID, bool status) {
        for (int i = 0; i < totalNodes; i++) {
            for (Pipeline &p : adjacencyList[i]) {
                if (p.pipelineID == pipelineID) {
                    p.isActive = status;
                    return true;
                }
            }
        }
        cout << "\nPipeline not found!\n";
        return false;
    }
    // Display complete network // TC (V+E)
    void displayNetwork(){
        if (totalNodes == 0) {
            cout << "\nWater network is empty.\n";
            return;
        }
        cout << "\n========== AQUAGRID WATER NETWORK ==========\n";
        for (int i = 0; i < totalNodes; i++) {
            cout << "\nNode: " << nodes[i].name << " (ID: " << nodes[i].nodeID << ")";
            if (adjacencyList[i].empty()) {
                cout << "\n  No outgoing pipelines.\n";
            }
            for (Pipeline p : adjacencyList[i]) {
                cout << "\n  |-- Pipeline " << p.pipelineID;
                cout << " --> Node " << p.destinationNodeID;
                cout << "\n      Capacity: "<< p.capacity << " Litres";
                cout << "\n      Distance: "<< p.distance << " Km";
                cout << "\n      Status: "<< (p.isActive ? "Active" : "Inactive") << endl;
            }
        }
    }
    // Display number of nodes // TC (1)
    int getTotalNodes(){
        return totalNodes;
    }
    // Get node using its array index // TC (1)
     Node* getNodeAt(int index){
        if (index < 0 || index >= totalNodes) {
            return NULL;
        }
        return &nodes[index];
    }
    // Get node index using node ID // TC (V)
    int getNodeIndex(int nodeID){
        return findNodeIndex(nodeID);
    }
    // Get outgoing pipelines of a particular node // TC (V)
    list<Pipeline>* getOutgoingPipelines(int sourceNodeID){
        int index = findNodeIndex(sourceNodeID);
        if (index == -1) {
            return NULL;
        }
        return &adjacencyList[index];
    }
    // Get pipeline information by ID // TC (V+E)
    bool getPipelineByID(int pipelineID, Pipeline &result){
        for (int i = 0; i < totalNodes; i++) {
            for (Pipeline p : adjacencyList[i]) {
                if (p.pipelineID == pipelineID) {
                    result = p;
                    return true;
                }
            }
        }
        return false;
    }
};