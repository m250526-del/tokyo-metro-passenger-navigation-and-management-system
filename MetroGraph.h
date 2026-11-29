#ifndef METROGRAPH_h
#define METROGRAPH_h

#include "STRUCTURE.h"
#include "Min_Heap.h"
#include "Deque.h"
#include <queue>
#include <stack>

const int inf = 999999;

class MetroGraph {
    
    static const int maxStation = 350, maxLines = 30;

    StationNode **station;
    int stationCount;

    string lineNames[maxLines];
    int lineCount;

    StationNode* findStation(string code);
    int getLineIndex(string lineName);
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