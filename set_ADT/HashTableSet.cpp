#include "Set.h"

/**
 * Implement the HashTableSet methods correctly
 */
unsigned int HashTableSet::size() {
    /* YOUR CODE HERE */
    unsigned int size = ht.size();
    return size;
}

void HashTableSet::insert(string s) {
    /* YOUR CODE HERE */
    ht.insert(s);
}

void HashTableSet::remove(const string & s) {
    /* YOUR CODE HERE */
    ht.erase(s);
}

bool HashTableSet::find(const string & s) {
    /* YOUR CODE HERE */
    unordered_set<string>::iterator iter = ht.find(s);
    if(iter == ht.end())
    return false;
    else
    return true;
}
