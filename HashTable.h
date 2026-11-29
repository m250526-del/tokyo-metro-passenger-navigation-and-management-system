#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
using namespace std;

struct HashNode {
    string key;
    int stationIndex;
    HashNode *next;

    HashNode(string key, int stationIndex) {
        this->key = key;
        this->stationIndex = stationIndex;
        next = NULL;
    }
};

string toLower(string text);

class HashTable {

    static const int tableSize = 601;

    HashNode **table;

    int hashFunction(string key);

public:

    HashTable();
    void insert(string key, int stationIndex);
    HashNode* getChain(string key);
    ~HashTable();
};

#endif
