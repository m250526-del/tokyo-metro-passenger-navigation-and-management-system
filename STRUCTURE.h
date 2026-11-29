#ifndef STRUCTURE_H
#define STRUCTURE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

struct ConnectionNode {
    int targetIndex;
    double distance;
    int duration, type_id;
    string type;
    ConnectionNode* next;

    ConnectionNode(int destIndex, double dist, int type_id, int time) {
        this->targetIndex = destIndex;
        this->distance = dist;
        next = NULL;
        duration = time;
        this->type_id = type_id;

        if (type_id == 0) type = "walk";
        else if (type_id == 1) type = "ride";
        else type = "ground";
    }
};

struct StationNode {
    string code, name, japneseName;
    int lineIndex;

    ConnectionNode *head;

    StationNode(string code, string name, string japneseName, int lineIndex) {
        this->code = code;
        this->name = name;
        this->japneseName = japneseName;
        this->lineIndex = lineIndex;

        head = NULL;
    }
};

struct HeapNode {
    int stationIndex;
    double distance;

    HeapNode() {
        stationIndex = -1;
        distance = -1;
    }

    HeapNode(int index, double dist) {
        stationIndex = index;
        distance = dist;
    }
};



struct DequeNode {
    int stationIndex;
    int lineIndex;
    int changes;

    DequeNode *next, *prev;

    DequeNode(int stationIndex, int lineIndex, int changes) {
        this->lineIndex = lineIndex;
        this->stationIndex = stationIndex;
        this->changes = changes;

        next = prev = NULL;
    }

    DequeNode() {
        stationIndex = -1;
        lineIndex = -1;
        changes = 0;

        next = prev = NULL;
    }

};

struct HistoryNode {
    string source, destination, date;
    double distance;
    int trainChanges;

    HistoryNode *next, *prev;

    HistoryNode(string src, string dest, string date, double dist, int trainChange) {
        source = src, destination = dest;
        this->date = date;
        distance = dist;
        this->trainChanges = trainChange;

        prev = next = NULL;
    }
};

struct Reservation {
    int passengerId;
    string source;
    string destination;
    int priority;
    int arrivalOrder;

    Reservation() {
        passengerId = -1, priority = 0, arrivalOrder = 0;
    }
};

struct QueueNode {
    Reservation data;
    QueueNode *next;

    QueueNode(Reservation res) {
        data = res;
        next = NULL;
    }
};



#endif