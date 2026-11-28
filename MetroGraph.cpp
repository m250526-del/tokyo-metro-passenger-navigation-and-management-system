#include "MetroGraph.h"

MetroGraph::MetroGraph() {
    station = new StationNode*[MAX_STATION];

    for (int i = 0; i < MAX_STATION; i++) {
        station[i] = NULL;
    }
    stationCount = 0;
    
}

StationNode* MetroGraph::findStation(string code) {
       
    for(int i = 0; i < stationCount; i++) {
        if (station[i]->code == code) {
            return station[i];
        }
    }
    return NULL;
}

void MetroGraph::addStation(string code, string name, string japneseName) {

    if (stationCount == MAX_STATION) {
        cout << "Station capacity is Full...\n";
        return;
    }

    if (findStation(code) != NULL) {
        cout << "The station already exist...\n";
        return;
    }

    StationNode *newNode = new StationNode(code, name, japneseName);

    station[stationCount] = newNode;
    stationCount++;

    
}

void MetroGraph::addConnection(string src, string dest, double dist, int type_id, int time) {

    StationNode *s = findStation(src);
    StationNode *d = findStation(dest);

    if (s == NULL || d == NULL) {
        cout << "Station not exist...\n";
        return;
    }

    ConnectionNode *newNode = new ConnectionNode(dest, dist, type_id, time);

    if (s->head == NULL) {
        s->head = newNode;
    }
    else {
        newNode->next = s->head;
        s->head = newNode;
    }

}

void MetroGraph::LoadStations(string FilePath) {

    ifstream file(FilePath);
    
    if (!file.is_open()) {
        cout << "File could not found...\n";
        return;
    }

    string row;

    while (getline(file, row)) {

        stringstream ss(row);

        string code, name;
        int number;

        getline(ss, code, ',');
        ss >> number;

        if (number < 10) code += '0';

        code += to_string(number);

        ss.ignore();
        getline(ss, name);

        addStation(code, name, "");

    }

    file.close();
    
}

void MetroGraph::LoadLines(string FilePath) {
    ifstream file(FilePath);
    
    if (!file.is_open()) {
        cout << "File could not found...\n";
        return;
    }

    string row;

    while(getline(file, row)) {

        stringstream ss(row);

        string line, firstCode, secondCode;
        string value;

        getline(ss, line, ',');
        getline(ss, firstCode, ',');
        getline(ss, secondCode, ',');


        int first = stoi(firstCode);
        int second = stoi(secondCode);

        int totalConnections = second - first;      // 19 - 01 total number of stations

        double distance[MAX_STATION];
        int duration[MAX_STATION];

        for(int i = 0; i < totalConnections; i++) {
            getline(ss, value, ',');

            distance[i] = stod(value);
        }


        for(int i = 0; i < totalConnections; i++) {
            getline(ss, value, ',');

            if (stoi(value) <= 0) {
                duration[i] = -1;
            }
            else {
                duration[i] = stoi(value);
            }
        }

        for(int i = 0; i < totalConnections; i++) {

            int from = first + i, to = from + 1;

            string fromCode = line;
            string toCode = line;

            if (from < 10) fromCode += '0';
            if (to < 10) toCode += '0';

            fromCode += to_string(from);
            toCode += to_string(to);

            if (distance[i] < 0) continue;

            addConnection(fromCode, toCode, distance[i], 1, duration[i]);
            addConnection(toCode, fromCode, distance[i], 1, duration[i]);

        }
    }

    file.close();
}

void MetroGraph::loadJapneseNames(string FilePath) {
    ifstream file(FilePath);
    
    if (!file.is_open()) {
        cout << "File could not found...\n";
        return;
    }

    string row;

    while (getline(file, row)) {

        stringstream ss(row);

        string code, jap_name;
        int number;

        getline(ss, code, ',');
        ss >> number;

        if (number < 10) code += '0';

        code += to_string(number);

        ss.ignore();
        getline(ss, jap_name);

        StationNode *s = findStation(code);

        if (s) {
            s->japneseName = jap_name;
        }
    }

    file.close();

}


void MetroGraph::loadTransition(string FilePath) {
    ifstream file(FilePath);
    
    if (!file.is_open()) {
        cout << "File could not found...\n";
        return;
    }

    string row;

    while(getline(file, row)) {

        stringstream ss(row);

        string fromLetter, toLetter;
        string toCode, fromCode;

        string type, distance, duration;

        getline(ss, fromLetter, ',');
        getline(ss, fromCode, ',');
        getline(ss, toLetter, ',');
        getline(ss, toCode, ',');
        getline(ss, type, ',');
        getline(ss, distance, ',');
        getline(ss, duration);

        int time = stoi(duration);
        if(time <= 0) time = -1;


        fromCode = fromLetter + fromCode;
        toCode = toLetter + toCode;


        addConnection(fromCode, toCode, stod(distance), stoi(type), time);
        addConnection(toCode, fromCode, stod(distance), stoi(type), time);

    }

    file.close();
}

int MetroGraph::getStationIndex(string code) {
    for(int i = 0; i < stationCount; i++) {
        if (station[i]->code == code) {
            return i;
        }
    }

    return -1;
}

void MetroGraph::BFS(string startCode) {
    int index = getStationIndex(startCode);

    if (index == -1) {
        cout << "Starting station not Found...\n";
        return;
    }

    bool visited[MAX_STATION] = {false};

    queue<StationNode*> q;

    q.push(station[index]);

    
    visited[index] = true;
    
    while (!q.empty()) {
        ConnectionNode* curr = q.front()->head;
        cout << q.front()->code << " ";

        q.pop();

        while (curr) {
            index = getStationIndex(curr->target_id);

            if (index != -1 && !visited[index]) {

                q.push(station[index]);
                visited[index] = true;
            }

            curr = curr->next;
        }
    }

}

void MetroGraph::DFS(string startCode) {

    int index = getStationIndex(startCode);

    if (index == -1) {
        cout << "Starting station not Found...\n";
        return;
    }

    bool visited[MAX_STATION] = {false};

    stack<StationNode*> st;

    st.push(station[index]);
    visited[index] = true;

    while (!st.empty()) {
        ConnectionNode *curr = st.top()->head;

        cout << st.top()->code << " ";

        st.pop();

        while (curr) {
            index = getStationIndex(curr->target_id);

            if (index != -1 && !visited[index]) {
                st.push(station[index]);
                visited[index] = true;
            }

            curr = curr->next;

        }

    }

}

void MetroGraph::display() {
    StationNode **iter = station;

    for(int i = 0; i < stationCount; i++) {

        ConnectionNode* curr = iter[i]->head;

        cout << iter[i]->code << " -> "; 
        while (curr) {
            cout << curr->target_id << " ";
            curr = curr->next;
        }
        cout << endl;
    }
}

void MetroGraph::displayName() {
    StationNode **iter = station;

    for(int i = 0; iter[i] != NULL; i++) {
        cout << iter[i]->code << " " << iter[i]->name << " " << iter[i]->japneseName << endl;
    }
}


void MetroGraph::Dijkstra(string startCode, string destCode) {

    int start = getStationIndex(startCode);
    int dest = getStationIndex(destCode);

    if (start == -1 || dest == -1) {
        cout << "Station not Found...\n";
        return;
    }

    double distance[MAX_STATION];
    int previous[MAX_STATION];
    bool visited[MAX_STATION] = {false};


    for (int i = 0; i < MAX_STATION; i++) {
        previous[i] = -1;
        distance[i] = INF;
    }

    distance[start] = 0;

    MIN_HEAP h;

    h.insert(start, 0);

    while(!h.isEmpty()) {

        HeapNode curr = h.extractMin();

        int u = curr.stationIndex;

        if (visited[u]) continue;

        visited[u] = true;

        if (u == dest) break;

        ConnectionNode *edge = station[u]->head;

        while(edge) {

            int v = getStationIndex(edge->target_id);

            if (v != -1 && !visited[v] && edge->distance >= 0) {
                double dist = distance[u] + edge->distance;

                if (dist < distance[v]) {
                    distance[v] = dist;
                    previous[v] = u;

                    if (h.PresentInHeap(v)) {
                        h.updateHeap(v, dist);
                    }
                    else {
                        h.insert(v, dist);
                    }
                }
            }

            edge = edge->next;
        }

    }

    if (distance[dest] == INF) {
        cout << "\nNo Route Available...\n";
        return;
    }

    int path[MAX_STATION];
    int pathSize = 0;

    int current = dest;

    while (current != -1) {
        path[pathSize++] = current;
        current = previous[current];
    }

    cout << "\nShortest Route:\n";

    for(int i = pathSize - 1; i >= 0; i--) {
        cout << station[path[i]]->code;

        if (i > 0) cout << " -> ";
    }
    cout << "\nTotal Distance: " << distance[dest] << "km\n";

    
}



string MetroGraph::getStationLine(string code) {
    string line = "";
    int i = 0;

    while (i < code.length() && !isdigit(code[i])) {
        line += code[i];
        i++;
    }

    return line;
}


void MetroGraph::minimumChanges(string startCode, string endCode, double &totalDistance, int &totalChanges) {
    totalDistance = -1;
    totalChanges = -1;

    int startIndex = getStationIndex(startCode);
    int endIndex = getStationIndex(endCode);

    if (startIndex == -1 || endIndex == -1) {
        cout << "Invalid station code.\n";
        return;
    }

    string lineNames[MAX_LINES];
    int lineCount = 0;


    for (int i = 0; i < stationCount; i++) {

        string line = getStationLine(station[i]->code);     
        bool found = false;

        for (int j = 0; j < lineCount; j++) {           // for checking the duplicates
            if (lineNames[j] == line) {
                found = true;
                break;
            }
        }

        if (!found) {
            if (lineCount == MAX_LINES) {
                cout << "Maximum line capacity exceeded.\n";
                return;
            }

            lineNames[lineCount++] = line;
        }
    }

    const int NO_LINE = MAX_LINES;

    int changes[MAX_STATION][MAX_LINES + 1];

    int parentStation[MAX_STATION][MAX_LINES + 1];
    int parentLine[MAX_STATION][MAX_LINES + 1];

    for (int i = 0; i < MAX_STATION; i++) {
        for (int j = 0; j <= MAX_LINES; j++) {
            changes[i][j] = INT_MAX;
            parentStation[i][j] = -1;
            parentLine[i][j] = -1;
        }
    }


    Deque dq;

    changes[startIndex][NO_LINE] = 0;
    dq.pushFront(startIndex, "", 0);

    DequeNode current;

    while(!dq.isEmpty()) {

        dq.popFront(current);

        int u = current.stationIndex;
        string currentLine = current.line;
        int currentChanges = current.changes;


        int currentLineIndex = NO_LINE;

        for(int i = 0; i < lineCount; i++) {
            if(lineNames[i] == currentLine) {
                currentLineIndex = i;
                break;
            }
        }

        if (currentChanges != changes[u][currentLineIndex]) continue;

        ConnectionNode *edge = station[u]->head;

        while(edge) {
            
            int v = getStationIndex(edge->target_id);

            if (v == -1) {
                edge = edge->next;
                continue;
            }

            string nextLine = currentLine;
            int extraChanges = 0;

            if(edge->type_id == 1) {

                nextLine = getStationLine(edge->target_id);

                if(currentLine != "" && currentLine != nextLine) extraChanges = 1;
            }

            int nextLineIndex = NO_LINE;

            for(int i = 0; i < lineCount; i++) {
                if(lineNames[i] == nextLine) {
                    nextLineIndex = i;
                    break;
                }
            }

            int newChanges = currentChanges + extraChanges;

            if (newChanges < changes[v][nextLineIndex]) {

                changes[v][nextLineIndex] = newChanges;

                parentStation[v][nextLineIndex] = u;
                parentLine[v][nextLineIndex] = currentLineIndex;

                if (extraChanges == 0) {
                    dq.pushFront(v, nextLine, newChanges);
                }
                else {
                    dq.pushBack(v, nextLine, newChanges);
                }

            }
            edge = edge->next;

        }

    }

    int answer = INF, bestLine = -1;

    for(int j = 0; j <= MAX_LINES; j++) {
        if(changes[endIndex][j] < answer) {

            answer = changes[endIndex][j];
            bestLine = j;
        }
    }

    if (answer == INF) {
        cout << "No route found.\n";
        return;
    }

    const int MAX_STATES = MAX_STATION * (MAX_LINES + 1);

    int pathStation[MAX_STATES], pathLine[MAX_STATES];
    int pathCount = 0;

    int u = endIndex, line = bestLine;


    while(pathCount < MAX_STATES) {

        pathStation[pathCount] = u;
        pathLine[pathCount] = line;
        pathCount++;

        if (u == startIndex && line == NO_LINE) break;

        int prevStation = parentStation[u][line];
        int prevLine = parentLine[u][line];

        if (prevStation == -1 || prevLine == -1) {
            cout << "Route reconstruction failed.\n";
            return;
        }

        u = prevStation;
        line = prevLine;
    }


    if (pathStation[pathCount - 1] != startIndex) {
        cout << "Route reconstruction failed.\n";
        return;
    }

    totalDistance = 0;

    for (int i = pathCount - 1; i > 0; --i) {
        int fromIndex = pathStation[i];
        int toIndex = pathStation[i - 1];
        ConnectionNode *edge = station[fromIndex]->head;
        bool edgeFound = false;

        while(edge != NULL) {

            if (edge->target_id == station[toIndex]->code) {
                if (edge->distance >= 0) {
                    totalDistance += edge->distance;
                }
                edgeFound = true;
                break;
            }

            edge = edge->next;
        }

        if (!edgeFound) {
            cout << "Route distance calculation failed.\n";
            totalDistance = -1;
            return;
        }
    }

    totalChanges = answer;

    cout << "\n========== JOURNEY DETAILS ==========\n";
    cout << "\nStation Sequence:\n";


    for (int i = pathCount - 1; i >= 0; i--) {

        int index = pathStation[i];

        cout << station[index]->code;

        if (i > 0)
            cout << " -> ";
    }

    cout << "\n";
    cout << "\nRailway Lines Used:\n";

    string previousLine = "";
    bool firstLine = true;

    for(int i = pathCount - 1; i >= 0; i--) {
        int lineIndex = pathLine[i];

        if(lineIndex == NO_LINE) continue;

        string current = lineNames[lineIndex];

        if (current != previousLine) {

            if (!firstLine) cout << " -> ";

            cout << current;

            previousLine = current;
            firstLine = false;
        }
    }

    if (firstLine)
        cout << "No train required";

    cout << "\n";



    bool foundChange = false;

    for (int i = pathCount - 2; i >= 0; i--) {

        int previousLineIndex = pathLine[i + 1];
        int currentLineIndex = pathLine[i];

        if (previousLineIndex != NO_LINE &&
            currentLineIndex != NO_LINE &&
            previousLineIndex != currentLineIndex) {

            int changeStation = pathStation[i + 1];

            cout << station[changeStation]->code
                << " (" << station[changeStation]->name << ")"
                << ": " << lineNames[previousLineIndex]
                << " -> " << lineNames[currentLineIndex] << "\n";

            foundChange = true;
        }
    }

    if (!foundChange) cout << "No train changes required.\n";

    cout << "\nTotal Train Changes: " << answer << "\n";
    cout << "=====================================\n";

}
