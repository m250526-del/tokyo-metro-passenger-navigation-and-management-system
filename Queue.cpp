#include "Queue.h"

Queue::Queue() {
    front = rear = NULL;
}

bool Queue::isEmpty() {
    return front == NULL;
}

void Queue::enqueue(int passengerId, string source, string destination) {

    Reservation res;

    res.passengerId = passengerId;
    res.source = source;
    res.destination = destination;
    res.priority = 0;

    QueueNode *newNode = new QueueNode(res);

    if (isEmpty())  front = rear = newNode;
    else {
        rear->next = newNode;
        rear = newNode;
    }

    size++;

    cout << "Reservation Added Successfully.\n";
}

Reservation Queue::dequeue() {

    if (isEmpty()) {
        cout << "Reservation Queue is Empty...\n";
        return Reservation();
    }

    QueueNode *tmp = front;

    Reservation request = tmp->data;

    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    delete tmp;
    tmp = NULL;
    size--;

    return request;

}

void Queue::display() {

    if (isEmpty()) {
        cout << "Reservation Queue is Empty...\n";
        return;
    }

    cout << "\n--- Normal Reservations ---\n";

    QueueNode *current = front;

    while (current != NULL) {

        cout << "Passenger ID: " << current->data.passengerId << ", Source: " << current->data.source << ", Destination: " << current->data.destination << "\n";

        current = current->next;
    }
}


Queue::~Queue() {
    while (front != NULL) {
        QueueNode *temp = front;
        front = front->next;
        delete temp;
    }

    rear = NULL;
    size = 0;
}
