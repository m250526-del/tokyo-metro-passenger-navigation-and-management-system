#ifndef HISTORY_H
#define HISTORY_H

#include "STRUCTURE.h"

class History {
    int passengerId;
    HistoryNode *head, *tail, *current;

    string getFileName();
    void addToList(string source, string destination, string date, double distance, int trainChanges);

public:
    History(int id); 
    void saveJourney(string source, string destination, string date, double distance, int trainChanges);
    void loadHistory();
    void showCurrentJourney();
    void previousJourney();
    void nextJourney();
    ~History();
};

#endif