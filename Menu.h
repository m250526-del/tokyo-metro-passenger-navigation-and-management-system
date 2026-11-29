#ifndef MENU_H
#define MENU_H

#include "METROGRAPH.h"
#include "PRIORITY_QUEUE.h"
#include "HISTORY.h"

const int normalPriority = 0;
const int vipPriority = 1;

// Reads an integer. Returns false (and clears the bad input) when the user types something that is not a number.
bool readInt(int &value) {

    if (cin >> value) {
        return true;
    }

    cin.clear();
    cin.ignore(10000, '\n');

    return false;
}

void processReservation(MetroGraph &metro, Reservation res) {

    cout << "Proceesing Reservation...\n";

    double distance;
    int changes;

    metro.minimumChanges(res.source, res.destination, distance, changes);

    if (distance == -1) {
        cout << "\nReservation cannot be completed.\n";
        return;
    }

    string date;
    cout << "Enter journey date (DD-MM-YYYY): ";
    cin >> date;

    History history(res.passengerId);

    history.loadHistory();

    history.saveJourney(res.source, res.destination, date, distance, changes);
}

void openHistory(int passengerId) {

    History history(passengerId);
    history.loadHistory();

    int choice = -1;

    do {

        system("cls");

        cout << "\n========== TRAVEL HISTORY ==========\n";
        cout << "1. Show Current Journey\n";
        cout << "2. Previous Journey\n";
        cout << "3. Next Journey\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input.\n";
            choice = -1;
        }
        else {

            switch (choice) {

            case 1:
                history.showCurrentJourney();
                break;

            case 2:
                history.previousJourney();
                break;

            case 3:
                history.nextJourney();
                break;

            case 0:
                cout << "Returning to menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
            }
        }

        if (choice != 0) {
            system("pause");
        }

    } while (choice != 0);
}

// Adds one reservation to the shared priority queue with the given priority (0 = normal, 1 = VIP/special).
void addReservation(MAX_HEAP &reservations, int priority) {

    if (reservations.isFull()) {
        cout << "Reservation Queue is Full...\n";
        return;
    }

    int passengerId;
    string source, destination;

    cout << "Enter passenger ID: ";

    if (!readInt(passengerId)) {
        cout << "Invalid input.\n";
        return;
    }

    cout << "Enter source station code: ";
    cin >> source;

    cout << "Enter destination station code: ";
    cin >> destination;

    reservations.insert(passengerId, source, destination, priority);

    if (priority == vipPriority) {
        cout << "Priority reservation added successfully.\n";
    }
    else {
        cout << "Normal reservation added successfully.\n";
    }
}

// Asks for a station code and shows that station's details.
void searchStationByCode(MetroGraph &metro) {

    string code;

    cout << "Enter station code: ";
    cin >> code;

    metro.searchByCode(code);
}

// Asks for a station name and shows every station with that name. The whole line is read because some names contain spaces.
void searchStationByName(MetroGraph &metro) {

    string name;

    cout << "Enter station name: ";
    cin.ignore(10000, '\n');
    getline(cin, name);

    metro.searchByName(name);
}

void fastestRoute(MetroGraph &metro) {

    string source, destination;

    cout << "Enter source station code: ";
    cin >> source;

    cout << "Enter destination station code: ";
    cin >> destination;

    metro.Dijkstra(source, destination);
}

void fewestChangesRoute(MetroGraph &metro) {

    string source, destination;

    cout << "Enter source station code: ";
    cin >> source;

    cout << "Enter destination station code: ";
    cin >> destination;

    double distance;
    int changes;

    metro.minimumChanges(source, destination, distance, changes);
}

void viewHistory() {

    int passengerId;

    cout << "Enter passenger ID: ";

    if (!readInt(passengerId)) {
        cout << "Invalid input.\n";
        return;
    }

    openHistory(passengerId);
}

void processNextReservation(MetroGraph &metro, MAX_HEAP &reservations) {

    if (reservations.isEmpty()) {
        cout << "No reservations waiting.\n";
        return;
    }

    Reservation res = reservations.extractMax();
    processReservation(metro, res);
}

// Handles options 1-7, which are identical in the passenger and administrator menus. Returns false if the choice is not one of them.
bool handleCommonChoice(int choice, MetroGraph &metro) {

    switch (choice) {

    case 1:
        metro.displayName();
        return true;

    case 2:
        metro.display();
        return true;

    case 3:
        searchStationByCode(metro);
        return true;

    case 4:
        searchStationByName(metro);
        return true;

    case 5:
        fastestRoute(metro);
        return true;

    case 6:
        fewestChangesRoute(metro);
        return true;

    case 7:
        viewHistory();
        return true;
    }

    return false;
}

void passengerMenu(MetroGraph &metro, MAX_HEAP &reservations) {

    int choice = -1;

    do {

        system("cls");

        cout << "\n========== PASSENGER MENU ==========\n";
        cout << "1. Explore Station Names\n";
        cout << "2. Display Station Codes\n";
        cout << "3. Search Station by Code\n";
        cout << "4. Search Station by Name\n";
        cout << "5. Plan Fastest Route (Minimum Distance)\n";
        cout << "6. Plan Route (Minimum Train Changes)\n";
        cout << "7. View Travel History\n";
        cout << "8. Add Normal Reservation\n";
        cout << "9. Add Priority Reservation (VIP / Special)\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input.\n";
            choice = -1;
            system("pause");
            continue;
        }

        if (!handleCommonChoice(choice, metro)) {

            switch (choice) {

            case 8:
                addReservation(reservations, normalPriority);
                break;

            case 9:
                addReservation(reservations, vipPriority);
                break;

            case 0:
                cout << "Returning to main menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
            }
        }

        if (choice != 0) {
            system("pause");
        }

    } while (choice != 0);
}

void adminMenu(MetroGraph &metro, MAX_HEAP &reservations) {

    int choice = -1;

    do {

        system("cls");

        cout << "\n========== ADMINISTRATOR MENU ==========\n";
        cout << "1. Explore Station Names\n";
        cout << "2. Display Station Codes\n";
        cout << "3. Search Station by Code\n";
        cout << "4. Search Station by Name\n";
        cout << "5. Plan Fastest Route (Minimum Distance)\n";
        cout << "6. Plan Route (Minimum Train Changes)\n";
        cout << "7. View Travel History\n";
        cout << "8. Process Next Reservation\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input.\n";
            choice = -1;
            system("pause");
            continue;
        }

        if (!handleCommonChoice(choice, metro)) {

            switch (choice) {

            case 8:
                processNextReservation(metro, reservations);
                break;

            case 0:
                cout << "Returning to main menu...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
            }
        }

        if (choice != 0) {
            system("pause");
        }

    } while (choice != 0);
}

void Menu(MetroGraph &metro, MAX_HEAP &reservations) {

    int choice = -1;

    do {

        system("cls");

        cout << "\n========== TOKYO METRO SYSTEM ==========\n";
        cout << "1. Passenger\n";
        cout << "2. Administrator\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!readInt(choice)) {
            cout << "Invalid input.\n";
            choice = -1;
            system("pause");
            continue;
        }

        switch (choice) {

        case 1:
            passengerMenu(metro, reservations);
            break;

        case 2:
            adminMenu(metro, reservations);
            break;

        case 0:
            cout << "Exiting Tokyo Metro System...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
            system("pause");
        }

    } while (choice != 0);
}

#endif
