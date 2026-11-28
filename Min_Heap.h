#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include "STRUCTURE.h"

class MIN_HEAP {
    static const int capacity = 350;
    HeapNode *heap;
    int position[capacity];
    int size;

    void procolateUp(int i);
    void procolateDown(int i);
public:

    MIN_HEAP();
    void insert(int stationIndex, double distance);
    HeapNode extractMin();
    HeapNode getMin();
    bool isEmpty();
    bool PresentInHeap(int stationIndex);
    void updateHeap(int stationIndex, double distance);
    ~MIN_HEAP();
};



#endif