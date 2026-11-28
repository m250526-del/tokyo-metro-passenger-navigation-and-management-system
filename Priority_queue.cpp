#include "Priority_queue.h"

bool MAX_HEAP::HasHigherPriority(Reservation a, Reservation b) {
    if (a.priority > b.priority) return true;

    if (a.priority == b.priority && a.arrivalOrder < b.arrivalOrder) return true;

    return false;
}

void MAX_HEAP::procolateUp(int i) {

    while (i > 1) {
        int parent = i / 2;

        if (!HasHigherPriority(heap[i], heap[parent])) break;

        swap(heap[i], heap[parent]);

        i = parent;
    }
}

void MAX_HEAP::procolateDown(int i) {

    while (2 * i <= size) {

        int left = 2 * i, right = 2 * i + 1, highest = i;

        if (HasHigherPriority(heap[left], heap[highest])) highest = left;

        if (right <= size && HasHigherPriority(heap[right], heap[highest])) highest = right;

        if (highest == i) break;

        swap(heap[i], heap[highest]);

        i = highest;

    }
}


MAX_HEAP::MAX_HEAP() {
    heap = new Reservation[capacity + 1];

    size = 0;
    arrivalCounter = 0;
}

bool MAX_HEAP::isEmpty() {
    return size == 0;
}

bool MAX_HEAP::isFull() {
    return size == capacity;
}

void MAX_HEAP::insert(int passengerId, string source, string destination, int priority) {
    if(isFull()) {
        cout << "Reservation Queue is Full...\n";
        return;
    }

    Reservation res;

    res.passengerId = passengerId;
    res.source = source;
    res.destination = destination;
    res.priority = priority;
    res.arrivalOrder = arrivalCounter++;

    size++;

    heap[size] = res;
    procolateUp(size);
}

Reservation MAX_HEAP::extractMax() {

    if (isEmpty()) {
        cout << "The heap is Empty...\n";
        return Reservation();
    }

    Reservation highest = heap[1];
    swap(heap[1], heap[size]);

    size--;

    if (size > 1) procolateDown(1);
    return highest;
}

Reservation MAX_HEAP::getMax() {
    if (isEmpty()) {
        cout << "The heap is Empty...\n";
        return Reservation(); 
    }

    return heap[1];

}

void MAX_HEAP::display() {

    if (isEmpty()) {
        cout << "No pending reservations.\n";
        return;
    }

    cout << "\n--- Pending Reservations ---\n";

    for (int i = 1; i <= size; i++) {

        cout << "\nPassenger ID: " << heap[i].passengerId << ", Source: " <<  heap[i].source << ", Destination: " << heap[i].destination;
        cout << "\n";
    }
}

MAX_HEAP::~MAX_HEAP() {
    delete[] heap;
    heap = NULL;
}