#include <iostream>
#include <string>
#include <limits>
using namespace std;
#include "Graph.cpp"
#include "WaterDemand.cpp"
#include "Connectivity.cpp"
#include "WaterAllocation.cpp"
#include "FailureSimulator.cpp"
class AquaGridSystem
{
private:
    Graph graph;
    DemandManager demandManager;
    ConnectivityAnalyzer connectivity;
    WaterAllocation allocator;
    FailureSimulator failureSimulator;
public:
    void run()
    {
        int choice;
        do
        {
            cout << "\n========== AQUAGRID WATER DISTRIBUTION AND SHORTAGE MANAGEMENT SYSTEM ==========\n";
            cout << "1. Water Network Management\n";
            cout << "2. Water Demand Management\n";
            cout << "3. Network Connectivity\n";
            cout << "4. Pipeline Failure Management\n";
            cout << "5. Water Allocation Management\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice)
            {
                case 1: networkMenu(); break;
                case 2: demandMenu(); break;
                case 3: connectivityMenu(); break;
                case 4: failureMenu(); break;
                case 5: allocationMenu(); break;
                case 0: cout << "\nExiting AquaGrid...\n"; break;
                default: cout << "\nInvalid choice!\n";
            }

        } while (choice != 0);
    }
    // 1. WATER NETWORK MANAGEMENT
    void networkMenu()
    {
        int choice;
        do
        {
            cout << "\n----- WATER NETWORK MANAGEMENT -----\n";
            cout << "1. Add Node\n";
            cout << "2. Search Node\n";
            cout << "3. Add Pipeline\n";
            cout << "4. Display Complete Network\n";
            cout << "0. Back\n";
            cout << "Enter choice: ";
            cin >> choice;
            if (choice == 1)
            {
                Node n;
                cout << "Enter Node ID: ";
                cin >> n.nodeID;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter Node Name: ";
                getline(cin, n.name);
                cout << "Enter Node Type (Supply Source / Storage / Demand Area): ";
                getline(cin, n.type);
                cout << "Enter Location: ";
                getline(cin, n.location);
                graph.addNode(n);
            }
            else if (choice == 2)
            {
                int id;
                cout << "Enter Node ID: ";
                cin >> id;
                graph.searchNode(id);
            }
            else if (choice == 3)
            {
                Pipeline p;
                int sourceID;
                cout << "Enter Pipeline ID: ";
                cin >> p.pipelineID;
                cout << "Enter Source Node ID: ";
                cin >> sourceID;
                cout << "Enter Destination Node ID: ";
                cin >> p.destinationNodeID;
                cout << "Enter Pipeline Capacity: ";
                cin >> p.capacity;
                cout << "Enter Pipeline Distance: ";
                cin >> p.distance;
                int index = graph.getNodeIndex(sourceID);
                if (index == -1 || graph.getNodeIndex(p.destinationNodeID) == -1)
                {
                    cout << "Source or destination node does not exist!\n";
                }
                else
                {
                    Node* source = graph.getNodeAt(index);
                    p.sourceNodeID = sourceID;
                    p.isActive = true;
                    graph.addPipeline(*source, p);
                }
            }
            else if (choice == 4)
            {
                graph.displayNetwork();
            }

        } while (choice != 0);
    }
    // 2. WATER DEMAND MANAGEMENT
    void demandMenu()
    {
        int choice;
        do
        {
            cout << "\n----- WATER DEMAND MANAGEMENT -----\n";
            cout << "1. Add Demand Record\n";
            cout << "2. Display Demand Summary\n";
            cout << "0. Back\n";
            cout << "Enter choice: ";
            cin >> choice;
            if (choice == 1)
            {
                DemandRecord d;
                cout << "Enter Demand ID: ";
                cin >> d.demandID;
                cout << "Enter Demand Area Node ID: ";
                cin >> d.areaNodeID;
                cout << "Enter Daily Water Demand: ";
                cin >> d.dailyDemand;
                cout << "Enter Priority (1=Critical, 2=High, 3=Medium, 4=Low): ";
                cin >> d.priority;
                if (demandManager.addDemand(d, graph))
                    {
                        cout << "\nDemand record added successfully!\n";
                    }
            }
            else if (choice == 2)
            {
                demandManager.displayDemandSummary();
            }
        } while (choice != 0);
    }
    // 3. NETWORK CONNECTIVITY
    void connectivityMenu()
    {
        int choice;
        do
        {
            cout << "\n----- NETWORK CONNECTIVITY -----\n";
            cout << "1. Check Areas Receiving Water\n";
            cout << "0. Back\n";
            cout << "Enter choice: ";
            cin >> choice;
            if (choice == 1)
            {
                int sourceID;
                cout << "Enter Supply Source Node ID: ";
                cin >> sourceID;
                connectivity.BFS(graph, sourceID);
            }
        } while (choice != 0);
    }
    // 4. PIPELINE FAILURE MANAGEMENT
    void failureMenu()
    {
        int choice;
        do
        {
            cout << "\n----- PIPELINE FAILURE MANAGEMENT -----\n";
            cout << "1. Report Pipeline Failure\n";
            cout << "2. Restore Pipeline\n";
            cout << "3. View Inactive Pipelines\n";
            cout << "0. Back\n";
            cout << "Enter choice: ";
            cin >> choice;
            if (choice == 1)
            {
                int id;
                cout << "Enter Failed Pipeline ID: ";
                cin >> id;
                failureSimulator.simulateFailure(graph, connectivity, id);
            }
            else if (choice == 2)
            {
                int id;
                cout << "Enter Pipeline ID to Restore: ";
                cin >> id;
                failureSimulator.restorePipeline(graph, id);
            }
            else if (choice == 3)
            {
                bool found = false;
                for (int i = 0; i < graph.getTotalNodes(); i++)
                {
                    Node* node = graph.getNodeAt(i);
                    list<Pipeline>* pipelines =
                        graph.getOutgoingPipelines(node->nodeID);
                    for (Pipeline p : *pipelines)
                    {
                        if (!p.isActive)
                        {
                            p.displayPipeline();
                            found = true;
                        }
                    }
                }
                if (!found)
                    cout << "No inactive pipelines found.\n";
            }
        } while (choice != 0);
    }
    // 5. WATER ALLOCATION MANAGEMENT
    void allocationMenu()
    {
        int choice;
        do
        {
            cout << "\n----- WATER ALLOCATION MANAGEMENT -----\n";
            cout << "1. Allocate Available Water\n";
            cout << "2. View Allocation Details\n";
            cout << "3. View Shortage Details\n";
            cout << "0. Back\n";
            cout << "Enter choice: ";
            cin >> choice;
            if (choice == 1)
            {
                double availableWater;
                cout << "Enter Available Water: ";
                cin >> availableWater;
                double allocated = allocator.allocateWater(graph, demandManager, availableWater);
                if (allocated != -1)
                {
                    cout << "Total Water Allocated: " << allocated << endl;
                }
            }
            else if (choice == 2)
            {
                demandManager.displayDemands();
            }
            else if (choice == 3)
            {
                for (int i = 0; i < demandManager.getTotalRecords(); i++)
                {
                    DemandRecord* d = demandManager.getDemandAt(i);
                    cout << "\nDemand ID: " << d->demandID;
                    cout << "\nArea Node ID: " << d->areaNodeID;
                    cout << "\nDaily Demand: " << d->dailyDemand;
                    cout << "\nAllocated Water: " << d->allocatedWater;
                    cout << "\nShortage: " << d->shortage << endl;
                }
                demandManager.displayDemandSummary();
            }
        } while (choice != 0);
    }
};
int main()
{
    AquaGridSystem system;
    system.run();
    return 0;
}