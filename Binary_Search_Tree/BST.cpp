#include "BST.h"
#include <cstddef>
#include <vector>
#ifndef CLEARNODES
#define CLEARNODES
void clearNodes(BST::Node*);
#endif

/**
 * Implement the BST constructor
 */
BST::BST() {
    /* YOUR CODE HERE */
    root = nullptr;
}

/**
 * Implement the BST destructor
 */
BST::~BST() {
    /* YOUR CODE HERE */
    clearNodes(this->root);
    numElements = 0;   
}

/**
 * Implement size() correctly
 */
unsigned int BST::size() const {
    /* YOUR CODE HERE */
    if(root == nullptr)
    {
        return 0;
    }
    return numElements;   
}
/**
 * Implement clear() correctly without memory leaks
 */
void BST::clear() {
    /* YOUR CODE HERE */
    clearNodes(this->root);
    this->root = nullptr;
    numElements = 0;
}

void clearNodes(BST::Node* Node)
{
    if(Node != nullptr)
    {
        clearNodes(Node->leftChild);
        clearNodes(Node->rightChild);
        Node->data = 0;
        delete(Node);
        Node = nullptr;
    }
}

/**
 * Implement insert() correctly
 */
bool BST::insert(int element) {
    /* YOUR CODE HERE */
    Node *newNode;
    newNode = new Node(element);
    if(root == nullptr)
    {
        root = newNode;
        numElements = 1;
        return true;
    }
    
    Node *parent = nullptr;
    Node *curr   = root;
    while(curr != nullptr)
    {
        parent = curr;
        if(curr->data < element)
        {
            curr = curr->rightChild;
        }
        else if(curr->data > element)
        {
            curr = curr->leftChild;
        }
        else
        {
            return false;
        }
        
    }
    if(element < parent->data)
    {
        parent->leftChild = newNode;
        newNode->parent = parent;
        numElements++;
        return true;
    }
    else if(element > parent->data)
    {
        parent->rightChild = newNode;
        newNode->parent = parent;
        numElements++;
        return true;
    }
    return false;
}

/**
 * Implement find() correctly
 */
bool BST::find(const int & query) const {
    /* YOUR CODE HERE */
    Node *curr = root;
    while(curr != nullptr)
        {
            if(curr->data == query)
            {
                return true;
            }    
            else if(curr->data < query)
            {
                curr = curr->rightChild;  
            }
            else
            {
                curr = curr->leftChild;
            }
        }
    return 0;
}

/**
 * Implement the getLeftMostNode() function correctly
 */
BST::Node* BST::getLeftMostNode() {
    /* YOUR CODE HERE */
    if(root == nullptr)
    {
        return nullptr;
    }
    Node *curr = root;
    while(curr->leftChild != NULL)
    {
        curr = curr->leftChild;
    }
    return curr;
    
    
}

/**
 * Implement the BST::Node successor function correctly
 */
BST::Node* BST::Node::successor() {
    /* YOUR CODE HERE */
    Node *curr = this;
    if(curr->rightChild != nullptr)
    {
        curr = curr->rightChild;
        while(curr->leftChild != nullptr)
        {
            curr = curr->leftChild;
        }
        return curr;
    }
    else
    {
        Node *par = parent;
        while(curr->parent != nullptr && curr->parent->rightChild == curr)
        {
            curr = curr->parent;
            par  = curr->parent;
        }
        return par;
    }
}

