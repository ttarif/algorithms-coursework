#include "Set.h"

/**
 * Implement the LinkedListSet methods correctly
 */
unsigned int LinkedListSet::size() {
    /* YOUR CODE HERE */
    unsigned int size = linked.size();
    return size;
}

void LinkedListSet::insert(string s) {
    /* YOUR CODE HERE */
    list<string>::iterator iter = linked.begin();
    linked.insert(iter, s);

}

void LinkedListSet::remove(const string & s) {
    /* YOUR CODE HERE */
    linked.remove(s);
}

bool LinkedListSet::find(const string & s) {
    /* YOUR CODE HERE */
    list<string>::iterator iter = linked.begin();
    while(iter != linked.end()) {
        if(*iter == s)
        return true;
        else
        ++iter;
    }
    return false;
}
