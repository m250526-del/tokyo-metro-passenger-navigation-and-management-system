#include "Deque.h"

Deque::Deque() {
    size = 0;
    front = back = NULL;
}

bool Deque::isEmpty() {
    return size == 0;
}

void Deque::pushFront(int stationIndex, int lineIndex, int changes) {
    DequeNode *newNode = new DequeNode(stationIndex, lineIndex, changes);

    if (isEmpty()) {
        front = back = newNode;
    }
    else {
        newNode->next = front;
        front->prev = newNode;
        front = newNode;
    }

    size++;

}

void Deque::pushBack(int stationIndex, int lineIndex, int changes) {
    DequeNode *newNode = new DequeNode(stationIndex, lineIndex, changes);

    if (isEmpty()) {
        front = back = newNode;
    }
    else {
        back->next = newNode;
        newNode->prev = back;
        back = newNode;
    }

    size++;
}

bool Deque::popFront(DequeNode &value) {
    if (isEmpty()) return false;

    DequeNode *tmp = front;

    value.stationIndex = tmp->stationIndex;
    value.lineIndex = tmp->lineIndex;
    value.changes = tmp->changes;

    front = front->next;

    if (front != NULL) front->prev = NULL;
    else back = NULL;

    delete tmp;
    size--;

    return true;
}

Deque::~Deque() {
    DequeNode value;

    while (!isEmpty()) {
        popFront(value);
    }

}