#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "STRUCTURE.h"

class MAX_HEAP {
    static const int capacity = 500;

    Reservation* heap;
    int size;
    int arrivalCounter;

    bool HasHigherPriority(Reservation a, Reservation b);
    void procolateUp(int i);
    void procolateDown(int i);

public:

    MAX_HEAP();
    bool isEmpty();
    bool isFull();
    void insert(int passengerId, string source, string destination, int priority);
    Reservation extractMax();
    Reservation getMax();
    void display();
    ~MAX_HEAP();



};

#endif