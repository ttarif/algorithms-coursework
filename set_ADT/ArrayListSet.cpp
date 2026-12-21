#include "Set.h"

/**
 * Implement the ArrayListSet methods correctly
 */
unsigned int ArrayListSet::size() {
    /* YOUR CODE HERE */
    unsigned int size = arr.size();
    return size;
}

void ArrayListSet::insert(string s) {
    /* YOUR CODE HERE */
    vector<string>::iterator iter = arr.begin();
    arr.insert(iter, s);
}

void ArrayListSet::remove(const string & s) {
    /* YOUR CODE HERE */
    vector<string>::iterator iter = arr.begin();
    while(iter != arr.end()) {
        if(*iter == s)
        iter = arr.erase(iter);    
        else 
        ++iter;
    }
}

bool ArrayListSet::find(const string & s) {
    /* YOUR CODE HERE */
    vector<string>::iterator iter = arr.begin();
    while(iter != arr.end()) {
        if(*iter == s)
        return true;
        else
        ++iter;
    }
    return false;
}
