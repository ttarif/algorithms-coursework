#include "Set.h"

/**
 * Implement the RedBlackTreeSet methods correctly
 */
unsigned int RedBlackTreeSet::size() {
    /* YOUR CODE HERE */
    int size = rbt.size();
    return size;
}

void RedBlackTreeSet::insert(string s) {
    /* YOUR CODE HERE */
    set<string>::iterator iter = rbt.begin();
    rbt.insert(iter, s);
}

void RedBlackTreeSet::remove(const string & s) {
    /* YOUR CODE HERE */
    set<string>::iterator iter = rbt.begin();
    while(iter != rbt.end()) {
        if(*iter == s)
        iter = rbt.erase(iter);
        else
        ++iter;
    }
}

bool RedBlackTreeSet::find(const string & s) {
    /* YOUR CODE HERE */
    set<string>::iterator iter = rbt.begin();
    while(iter != rbt.end()) {
        if(*iter == s)
        return true;
        else
        ++iter;
    }
    return false;
}
