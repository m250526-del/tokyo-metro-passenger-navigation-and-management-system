#ifndef METROGRAPH_h
#define METROGRAPH_h

#include "STRUCTURE.h"
#include "Min_Heap.h"
#include "Deque.h"
#define INF 999999
#include <queue>
#include <stack>

class MetroGraph {
    
    static const int MAX_STATION = 350, MAX_LINES = 30;

    StationNode **station;
    int stationCount;

    StationNode* findStation(string code);
public:

    MetroGraph();
    void addStation(string code, string name, string japneseName);
    void addConnection(string src, string dest, double dist, int type_id, int time);
    void LoadStations(string FilePath);
    void LoadLines(string FilePath);
    void loadJapneseNames(string FilePath);
    void loadTransition(string FilePath);
    int getStationIndex(string code);
    void BFS(string startCode);
    void DFS(string startCode);
    void display();
    void displayName();
    void Dijkstra(string startCode, string destCode);
    string getStationLine(string code);
    void minimumChanges(string startCode, string endCode, double &totalDistance, int &totalChanges);

};



#endif