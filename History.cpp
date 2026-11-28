#include "History.h"

History::History(int id) {
    passengerId = id;
    head = tail = current = NULL;
}

void History::saveJourney(string source, string destination, string date, double distance, int trainChanges) {

    ofstream file(getFileName(), ios::app);

    if (!file.is_open()) {
        cout << "Could not open passenger file.\n";
        return;
    }

    file << source << "," << destination << "," << date << "," << distance << "," << trainChanges << '\n';

    file.close();
    addToList(source, destination, date, distance, trainChanges);

    current = tail;
    cout << "Journey Saved...\n";
}

void History::loadHistory() {
    ifstream file(getFileName());

    if (!file.is_open()) {
        cout << "No saved history found for passenger " << passengerId << ".\n";
        return;
    }

    HistoryNode *node = head;

    while (node != NULL) {
        HistoryNode *tmp = node;
        node = node->next;
        delete tmp;
    }

    head = tail = current = NULL;

    string row;

    while (getline(file, row)) {
        stringstream ss(row);

        string source, destination, date, distanceText, changesText;

        getline(ss, source, ',');
        getline(ss, destination, ',');
        getline(ss, date, ',');
        getline(ss, distanceText, ',');
        getline(ss, changesText);

        double distance = stod(distanceText);
        int trainChanges = stoi(changesText);

        addToList(source, destination, date, distance, trainChanges);
        
        current = tail;
    }
    file.close();
}

void History::showCurrentJourney() {
    if (current == NULL) {
        cout << "No journey to display.\n";
        return;
    }

    cout << "\n--- Journey Details ---\n";
    cout << "Passenger ID: " << passengerId << '\n';
    cout << "Source: " << current->source << '\n';
    cout << "Destination: " << current->destination << '\n';
    cout << "Date: " << current->date << '\n';
    cout << "Distance: " << current->distance << " km\n";
    cout << "Train changes: " << current->trainChanges << '\n';
}

void History::previousJourney() {
    if (current == NULL || current->prev == NULL) {
        cout << "No older journey.\n";
        return;
    }

    current = current->prev;
    showCurrentJourney();
}

void History::nextJourney() {
    if (current == NULL || current->next == NULL) {
        cout << "No newer journey.\n";
        return;
    }

    current = current->next;
    showCurrentJourney();
}

History::~History() {
    HistoryNode *node = head;

    while (node != NULL) {
        HistoryNode *temp = node;
        node = node->next;
        delete temp;
    }
}

string History::getFileName() {
    return "passengers/" + to_string(passengerId) + ".txt";
}

void History::addToList(string source, string destination, string date, double distance, int trainChanges) {
    HistoryNode *newNode = new HistoryNode(source, destination, date, distance, trainChanges);

    if (head == NULL) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}