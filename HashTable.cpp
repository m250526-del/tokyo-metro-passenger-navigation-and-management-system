#include "HashTable.h"
#include <cstdlib>

string toLower(string text) {

    for (int i = 0; i < text.length(); i++) {

        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = text[i] + 32;
        }
    }

    return text;
}

int HashTable::hashFunction(string key) {

    int hash = 0;

    for (int i = 0; i < key.length(); i++) {
        hash = (hash * 31 + abs(key[i])) % tableSize;
    }

    return hash;
}

HashTable::HashTable() {

    table = new HashNode*[tableSize];

    for (int i = 0; i < tableSize; i++) {
        table[i] = NULL;
    }
}

void HashTable::insert(string key, int stationIndex) {

    key = toLower(key);

    int bucket = hashFunction(key);

    HashNode *newNode = new HashNode(key, stationIndex);

    newNode->next = table[bucket];
    table[bucket] = newNode;
}

HashNode* HashTable::getChain(string key) {

    return table[hashFunction(toLower(key))];
}

HashTable::~HashTable() {

    for (int i = 0; i < tableSize; i++) {

        HashNode *node = table[i];

        while (node != NULL) {
            HashNode *temp = node;
            node = node->next;
            delete temp;
        }
    }

    delete [] table;
    table = NULL;
}
