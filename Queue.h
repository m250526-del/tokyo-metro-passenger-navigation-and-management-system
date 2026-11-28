#ifndef QUEUE_H
#define QUEUE_H

#include "STRUCTURE.h"

class Queue {

    QueueNode *front, *rear;
    int size;

public:

    Queue();
    bool isEmpty();
    void enqueue(int passengerId, string source, string destination);
    Reservation dequeue();
    void display();
    ~Queue();
    
    
};


#endif