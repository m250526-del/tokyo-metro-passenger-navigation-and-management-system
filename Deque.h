#ifndef DEQUE_H
#define DEQUE_H

#include "STRUCTURE.h"

class Deque {

    DequeNode *front, *back;
    int size;

public:

    Deque();
    bool isEmpty();
    void pushFront(int stationIndex, string line, int changes);
    void pushBack(int stationIndex, string line, int changes);
    bool popFront(DequeNode &value);
    ~Deque();
};


#endif