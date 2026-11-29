#include "HashTable.h"
#include <cstdlib>

// The ASCII difference between a capital letter and its small letter is always 32.
string toLower(string text) {

    for (int i = 0; i < text.length(); i++) {

        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = text[i] + 32;
        }
    }

    return text;
}

// Polynomial string hash: each character is multiplied in by 31 so its position matters.
// A character can be negative (bytes above 127 on some compilers), so its absolute value is used to keep the hash non-negative.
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

// Adds a key at the head of its bucket's chain. Keys are stored in lowercase.
void HashTable::insert(string key, int stationIndex) {

    key = toLower(key);

    int bucket = hashFunction(key);

    HashNode *newNode = new HashNode(key, stationIndex);

    newNode->next = table[bucket];
    table[bucket] = newNode;
}

// Returns the head of the chain for the key's bucket. The caller compares each node's key with its own lowercase search text.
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
