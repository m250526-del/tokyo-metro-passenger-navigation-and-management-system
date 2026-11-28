#include "MENU.h"

int main() {
    MetroGraph metro;

    metro.LoadStations("./tokyo-metro-data-master/data/stations_eng.csv");
    metro.LoadLines("./tokyo-metro-data-master/data/lines.csv");
    metro.loadTransition("./tokyo-metro-data-master/data/transitions.csv");
    metro.loadJapneseNames("./tokyo-metro-data-master/data/stations_jap.csv");

    Queue normalQueue;
    MAX_HEAP priorityQueue;

    Menu(metro, normalQueue, priorityQueue);

    return 0;
}