#include "HCTree.hpp"
#include <stack>
#define DELETETREE
void deleteTree(HCNode*);

/**
  * HCTree builder
**/
void HCTree::build(const vector<int>& freqs) {
    //create a priority queue to contain sets of trees
    priority_queue<HCNode*, vector<HCNode*>, HCNodePtrComp> HCforest;
    auto size = freqs.size();
    for(unsigned int i = 0; i<size; i++) {
        // freq != 0 -> push a forest to priority queue
        if(freqs[i] != 0) {
            leaves[i] = new HCNode(freqs[i], i);
            HCforest.push(leaves[i]);
        }
    }
    if(HCforest.size() == 1) {
        HCNode *parent = new HCNode(0, 0);
        HCforest.push(parent);
        root = parent;
    }
    while(HCforest.size() > 1) {
        // 2 lowest freq count saved & popped
        HCNode* first = HCforest.top();
        HCforest.pop();
        HCNode* second = HCforest.top();
        HCforest.pop(); 
        
        // create parent node using sum of first + second lowest freq
        int nodeCount = first->count + second->count;
        HCNode *parent = new HCNode(nodeCount, 0, second, first);
       
        // set node's parent
        first->p = parent;
        second->p = parent;
        
        root = parent; //set parent node as root node
        HCforest.push(parent); //push tree 
    }
}

/**
  * Helper function for HCTree Destructor
**/
void deleteTree(HCNode* t) {
    if(t != nullptr) {
        deleteTree(t->c0); // iterate left subtree
        deleteTree(t->c1); // iterate right subtree
        delete t; // delete current node
    }
    t = nullptr; // set node to nullptr
}

/**
  * HCTree Destructor
**/
HCTree::~HCTree() {
    deleteTree(root);
}

/**
  * HCTree encode function
**/
void HCTree::encode(byte symbol, BitOutputStream& out) const {
    HCNode* currNode = leaves[symbol]; //set curr node
    stack<int> s; // stack to push encoding from nodes
    while(currNode != root) {
        if(currNode->p->c0 == currNode) {
            s.push(0); // encode 0 for right node
        }
        else if(currNode->p->c1 == currNode) {
            s.push(1); // encode 1 for left node
        }
        currNode = currNode->p; // traverse upwards
    }
    while(s.size() != 0) {
        out.writeBit(s.top()); // write bit
        s.pop(); // pop curr bit
    }
}

/**
  * HCTree decode function
**/
int HCTree::decode(BitInputStream& in) const {
    HCNode* currNode = this->root; // initialize current node to root
    while(currNode->c0 != nullptr || currNode->c1 != nullptr) {
        unsigned char currBit = in.readBit();
        if(currBit == 0) {
            // advance to right child and set current node to it
            currNode = currNode->c0;        
        }   
        if(currBit == 1) {
            // advance to left child and set current node to it
            currNode = currNode->c1;        
        } 
    }
    return currNode->symbol;
}
