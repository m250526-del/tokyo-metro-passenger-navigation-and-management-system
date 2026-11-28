
#include "Min_Heap.h"

void MIN_HEAP::procolateUp(int i) {

    while (i > 1) {
        int parent = i / 2, minimum = i;

        if (heap[parent].distance <= heap[minimum].distance) break;

        swap(heap[parent], heap[minimum]);

        position[heap[minimum].stationIndex] = minimum;
        position[heap[parent].stationIndex] = parent;

        i = minimum;
    }
}

void MIN_HEAP::procolateDown(int i) {
    while (2 * i <= size) {
        int left = 2 * i, right = 2 * i + 1;
        int minimum = i;

        if (heap[left].distance < heap[minimum].distance) minimum = left;
        if (right <= size && heap[right].distance < heap[minimum].distance) minimum = right;

        if (minimum == i) break;
        swap(heap[minimum], heap[i]);

        position[heap[minimum].stationIndex] = minimum;
        position[heap[i].stationIndex] = i;

        i = minimum;
    }
}

MIN_HEAP::MIN_HEAP() {
    heap = new HeapNode[capacity + 1];
    size = 0;

    for(int i = 0; i < capacity; i++) {
        position[i] = -1;
    }
}

void MIN_HEAP::insert(int stationIndex, double distance) {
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

HeapNode MIN_HEAP::extractMin() {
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

HeapNode MIN_HEAP::getMin() {
    if (size == 0) {
        cout << "The heap is Empty...\n";
        return HeapNode();
    }

    return heap[1];
}

bool MIN_HEAP::isEmpty() {
    return size == 0;
}

bool MIN_HEAP::PresentInHeap(int stationIndex) {
    return position[stationIndex] != -1;
}

void MIN_HEAP::updateHeap(int stationIndex, double distance) {
    int i = position[stationIndex];

    if (i == -1) return;

    if (distance < heap[i].distance)  {
        heap[i].distance = distance;

        procolateUp(i);
    }
}


MIN_HEAP::~MIN_HEAP() {
    delete [] heap;
    heap = NULL;
}

