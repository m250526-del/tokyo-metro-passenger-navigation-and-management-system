#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
using namespace std;

// One entry in a bucket's chain. The key is stored in lowercase.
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

// Converts only the letters A-Z to a-z; every other character is left unchanged.
string toLower(string text);

// Hash table with chaining: an array of linked lists, each list holding the keys that share a bucket.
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
