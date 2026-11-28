#ifndef MENU_H
#define MENU_H

#include "METROGRAPH.h"
#include "QUEUE.h"
#include "PRIORITY_QUEUE.h"
#include "HISTORY.h"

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


void Menu(MetroGraph &metro, Queue &normalQueue, MAX_HEAP &priorityQueue) {

    int choice;

    do {


        system("cls");


        cout << "\n========== TOKYO METRO SYSTEM ==========\n";
        cout << "1. Explore Station Names\n";
        cout << "2. Display Station Codes\n";
        cout << "3. Plan Fastest Route (Minimum Distance)\n";
        cout << "4. Plan Route (Minimum Train Changes)\n";
        cout << "5. Add Normal Reservation\n";
        cout << "6. Add Priority Reservation\n";
        cout << "7. Process Next Normal Reservation\n";
        cout << "8. Process Highest Priority Reservation\n";
        cout << "9. View Passenger Travel History\n";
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

        case 5: {

            int passengerId;
            string source, destination;

            cout << "Enter passenger ID: ";
            cin >> passengerId;

            cout << "Enter source station code: ";
            cin >> source;

            cout << "Enter destination station code: ";
            cin >> destination;

            normalQueue.enqueue(passengerId, source, destination);

            break;

        }

        case 6: {

            int passengerId, priority;
            string source, destination;

            cout << "Enter passenger ID: ";
            cin >> passengerId;

            cout << "Enter source station code: ";
            cin >> source;

            cout << "Enter destination station code: ";
            cin >> destination;

            cout << "Enter priority (Highest Number  == Highest Priority): ";
            cin >> priority;

            priorityQueue.insert(passengerId, source, destination, priority);

            break;
        }
        
        case 7: {
            if (normalQueue.isEmpty()) {

                cout << "No normal reservations waiting.\n";
                break;
            }

            Reservation res = normalQueue.dequeue();
            processReservation(metro, res);
            break;
        }

        case 8: {

            if (priorityQueue.isEmpty()) {
                cout << "No priority reservations waiting.\n";
                break;
            }

            Reservation res = priorityQueue.extractMax();
            processReservation(metro, res);
            break;
        }

        case 9: {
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

    } while(choice != 0);


}



#endif