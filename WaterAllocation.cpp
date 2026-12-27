#pragma once
#include <iostream>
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