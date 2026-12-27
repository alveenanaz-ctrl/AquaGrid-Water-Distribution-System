#pragma once
#include <iostream>
#include <string>
#include "Graph.cpp"
using namespace std;
class DemandRecord {
public:
    int demandID;
    int areaNodeID;
    double dailyDemand;
    int priority;
    double allocatedWater;
    double shortage;
    // Default constructor
    DemandRecord() {
        demandID = 0;
        areaNodeID = 0;
        dailyDemand = 0;
        priority = 4;
        allocatedWater = 0;
        shortage = 0;
    }
    // Calculate remaining shortage
    void calculateShortage() {
        shortage = dailyDemand - allocatedWater;
        if (shortage < 0) {
            shortage = 0;
        }
    }
    // Display demand information
    void displayDemand(){
        cout << "\n----- Water Demand Information -----\n";
        cout << "Demand ID: " << demandID << endl;
        cout << "Area Node ID: " << areaNodeID << endl;
        cout << "Daily Demand: " << dailyDemand << " Litres" << endl;
        cout << "Priority: ";
        switch (priority) {
            case 1:
                cout << "Critical";
                break;
            case 2:
                cout << "High";
                break;
            case 3:
                cout << "Medium";
                break;
            case 4:
                cout << "Low";
                break;
            default:
                cout << "Unknown";
        }
        cout << endl;
        cout << "Allocated Water: "
             << allocatedWater << " Litres" << endl;
        cout << "Shortage: "
             << shortage << " Litres" << endl;
    }
};
class DemandManager {
private:
    static const int MAX_DEMANDS = 100;
    DemandRecord records[MAX_DEMANDS];
    int totalRecords;
    // Find demand record index using Demand ID
    int findDemandIndex(int demandID){
        for (int i = 0; i < totalRecords; i++) {
            if (records[i].demandID == demandID) {
                return i;
            }
        }
        return -1;
    }
    // Check whether an area already has a demand record
    bool areaDemandExists(int areaNodeID){
        for (int i = 0; i < totalRecords; i++) {
            if (records[i].areaNodeID == areaNodeID) {
                return true;
            }
        }
        return false;
    }
    // Validate whether the given node is a Demand Area???
    bool isValidDemandArea(int areaNodeID, Graph& graph){
        int index = graph.getNodeIndex(areaNodeID);
        if (index == -1) {
            return false;
        }
        
        Node* node = graph.getNodeAt(index);
        if (node == NULL) {
            return false;
        }
        return node->type == "Demand Area";
    }
    // Validate demand record information
    bool isValidDemand(DemandRecord& record){
        if (record.demandID <= 0) {
            return false;
        }
        if (record.areaNodeID <= 0) {
            return false;
        }
        if (record.dailyDemand <= 0) {
            return false;
        }
        if (record.priority < 1 || record.priority > 4) {
            return false;
        }
        return true;
    }
public:
    // Constructor
    DemandManager() {
        totalRecords = 0;
    }
    
    //TC (V)
    bool addDemand(DemandRecord& newRecord, Graph& graph) {
        if (totalRecords >= MAX_DEMANDS) {
            cout << "\nMaximum demand record limit reached!\n";
            return false;
        }
        if (!isValidDemand(newRecord)) {
            cout << "\nInvalid demand information!\n";
            return false;
        }
        if (findDemandIndex(newRecord.demandID) != -1) {
            cout << "\nDemand ID already exists!\n";
            return false;
        }
        if (!isValidDemandArea(newRecord.areaNodeID, graph)) {
            cout << "\nInvalid Demand Area Node ID!\n";
            return false;
        }
        if (areaDemandExists(newRecord.areaNodeID)) {
            cout << "\nThis area already has a demand record!\n";
            return false;
        }
        records[totalRecords] = newRecord;
        records[totalRecords].allocatedWater = 0;
        records[totalRecords].calculateShortage();
        totalRecords++;
        return true;
    }
    void displayDemands(){
        if (totalRecords == 0) {
            cout << "\nNo demand records available.\n";
            return;
        }
        cout << "\n========== WATER DEMAND RECORDS ==========\n";
        for (int i = 0; i < totalRecords; i++) {
            records[i].displayDemand();
        }
    }
    // Update allocated water for a demand record//TC (V)
    bool updateAllocation(int demandID, double allocatedAmount) {
        int index = findDemandIndex(demandID);
        if (index == -1) {
            cout << "\nDemand record not found!\n";
            return false;
        }
        if (allocatedAmount < 0 ||
            allocatedAmount > records[index].dailyDemand) {
            cout << "\nInvalid allocated water amount!\n";
            return false;
        }
        records[index].allocatedWater = allocatedAmount;
        records[index].calculateShortage();
        return true;
    }
    // Reset allocation before a new allocation process
    void resetAllocations() {
        for (int i = 0; i < totalRecords; i++) {
            records[i].allocatedWater = 0;
            records[i].calculateShortage();
        }
    }
    // Get total demand records
    int getTotalRecords(){
        return totalRecords;
    }
    // Get demand record using array index
    DemandRecord* getDemandAt(int index){
        if (index < 0 || index >= totalRecords) {
            return NULL;
        }
        return &records[index];
    }
    // Calculate total daily demand
    double calculateTotalDemand(){
        double total = 0;
        for (int i = 0; i < totalRecords; i++) {
            total += records[i].dailyDemand;
        }
        return total;
    }
    // Calculate total allocated water
    double calculateTotalAllocatedWater(){
        double total = 0;
        for (int i = 0; i < totalRecords; i++) {
            total += records[i].allocatedWater;
        }
        return total;
    }
    // Calculate total shortage
    double calculateTotalShortage(){
        double total = 0;
        for (int i = 0; i < totalRecords; i++) {
            total += records[i].shortage;
        }
        return total;
    }
    // Display overall demand summary
    void displayDemandSummary(){
        cout << "\n========== DEMAND SUMMARY ==========\n";
        cout << "Total Demand Records: "<< totalRecords << endl;
        cout << "Total Daily Demand: "<< calculateTotalDemand() << " Litres" << endl;
        cout << "Total Allocated Water: "<< calculateTotalAllocatedWater() << " Litres" << endl;
        cout << "Total Shortage: "<< calculateTotalShortage() << " Litres" << endl;
    }
};