#ifndef MENU_H
#define MENU_H

#include "METROGRAPH.h"
#include "PRIORITY_QUEUE.h"
#include "HISTORY.h"

const int normalPriority = 0;
const int vipPriority = 1;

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

    int choice;

    do {

        system("cls");

        cout << "\n========== TRAVEL HISTORY ==========\n";
        cout << "1. Show Current Journey\n";
        cout << "2. Previous Journey\n";
        cout << "3. Next Journey\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";

        cin >> choice;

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
            cout << "Returning to main menu...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

        if (choice != 0) system("pause");

    } while(choice != 0);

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
    cin >> passengerId;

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

void Menu(MetroGraph &metro, MAX_HEAP &reservations) {

    int choice;

    do {

        system("cls");

        cout << "\n========== TOKYO METRO SYSTEM ==========\n";
        cout << "1. Explore Station Names\n";
        cout << "2. Display Station Codes\n";
        cout << "3. Plan Fastest Route (Minimum Distance)\n";
        cout << "4. Plan Route (Minimum Train Changes)\n";
        cout << "5. Add Normal Reservation\n";
        cout << "6. Add Priority Reservation (VIP / Special)\n";
        cout << "7. Process Next Reservation\n";
        cout << "8. View Passenger Travel History\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {

        case 1:
            metro.displayName();
            break;

        case 2:
            metro.display();
            break;

        case 3: {

            string source, destination;

            cout << "Enter source station code: ";
            cin >> source;

            cout << "Enter destination station code: ";
            cin >> destination;

            metro.Dijkstra(source, destination);
            break;
        }

        case 4: {

            string source, destination;

            cout << "Enter source station code: ";
            cin >> source;

            cout << "Enter destination station code: ";
            cin >> destination;

            double distance;
            int changes;

            metro.minimumChanges(source, destination, distance, changes);
            break;
        }

        case 5:
            addReservation(reservations, normalPriority);
            break;

        case 6:
            addReservation(reservations, vipPriority);
            break;

        case 7: {

            if (reservations.isEmpty()) {
                cout << "No reservations waiting.\n";
                break;
            }

            Reservation res = reservations.extractMax();
            processReservation(metro, res);
            break;
        }

        case 8: {

            int passengerId;

            cout << "Enter passenger ID: ";
            cin >> passengerId;

            openHistory(passengerId);
            break;
        }

        case 0:
            cout << "Exiting Tokyo Metro System...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

        system("pause");

    } while (choice != 0);
}



#endif