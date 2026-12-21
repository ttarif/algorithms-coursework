#include "Set.h"
#define CLEARNODES
void clearNodes(MultiwayTrieSet::Node*);
/**
 * Implement the MultiwayTrieSet constructor
 */
MultiwayTrieSet::MultiwayTrieSet() {
    /* YOUR CODE HERE */
    root = new Node();
    numElements = 0;
}

/**
 * Implement the MultiwayTrieSet destructor
 */
MultiwayTrieSet::~MultiwayTrieSet() {
    /* YOUR CODE HERE */
    clearNodes(root);
    numElements = 0;
}
void clearNodes(MultiwayTrieSet::Node* Node) {
    if(Node == nullptr) {
        delete(Node);
        Node = nullptr;
        return;
        }
    else {
        for(auto iter = Node->children.begin(); iter != Node->children.end(); iter++) {
           clearNodes(iter->second);
     }
        delete Node;
        Node = nullptr;    
    }
}
/**
 * Implement the MultiwayTrieSet methods correctly
 */
unsigned int MultiwayTrieSet::size() {
    /* YOUR CODE HERE */
    if(root == nullptr)
        return 0;
    return numElements;
}

void MultiwayTrieSet::insert(string s) {
    /* YOUR CODE HERE */
    Node *curr = root;
    int len = s.length();
    for(int i = 0; i<len; i++) {
        char c = s.at(i);
        if(curr->children[c] == nullptr) {
            curr->children[c] = new Node();
        }
        curr = curr->children[c];
    }
    if(curr->isWord == false) {
        curr->isWord = true;
        numElements++;
    }
}

void MultiwayTrieSet::remove(const string & s) {
    /* YOUR CODE HERE */
    Node *curr = root;
    int len = s.length();
    for(int i = 0; i<len; i++) {
        char c = s.at(i);
        if(curr->children[c] == nullptr)
            break;
        else 
            curr = curr->children[c];        
    }
    if(curr->isWord == true) {
        curr->isWord = false;
        numElements--;
    }
}

bool MultiwayTrieSet::find(const string & s) {
    /* YOUR CODE HERE */
    Node *curr = root;
    int len = s.length();
    for(int i = 0; i<len; i++) {
        char c = s.at(i);
        if(curr->children[c] == nullptr)
            return false;
        else           
        curr = curr->children[c];  
    }
    if(curr->isWord == true)
        return true;
    else
    return false;  
}
