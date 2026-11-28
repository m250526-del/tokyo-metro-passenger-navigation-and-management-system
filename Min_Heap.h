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

    MIN_HEAP() {
        heap = new HeapNode[capacity + 1];
        size = 0;

        for(int i = 0; i < capacity; i++) {
            position[i] = -1;
        }
    }

    void insert(int stationIndex, double distance) {
        if (size == capacity) {
            cout << "Heap is Full...\n";
            return;
        }

        size++;
        heap[size].distance = distance;
        heap[size].stationIndex = stationIndex;

        position[stationIndex] = size;

        procolateUp(size);
    }

    HeapNode extractMin() {
        if (size == 0) {
            cout << "The heap is Empty...\n";
            return HeapNode();
        }

        HeapNode minimum = heap[1];
        swap(heap[1], heap[size]);

        position[minimum.stationIndex] = -1;

        if (size == 1) {
            size = 0;
            return minimum;
        }

        position[heap[size].stationIndex] = 1;

        size--;

        if (size > 0) {
            procolateDown(1);
        }

        return minimum;
    }

    HeapNode getMin() {
        if (size == 0) {
            cout << "The heap is Empty...\n";
            return HeapNode();
        }

        return heap[1];
    }

    bool isEmpty() {
        return size == 0;
    }

    bool PresentInHeap(int stationIndex) {
        return position[stationIndex] != -1;
    }

    void updateHeap(int stationIndex, double distance) {
        int i = position[stationIndex];

        if (i == -1) return;

        if (distance < heap[i].distance)  {
            heap[i].distance = distance;

            procolateUp(i);
        }
    }


    ~MIN_HEAP() {
        delete [] heap;
        heap = NULL;
    }

};



#endif