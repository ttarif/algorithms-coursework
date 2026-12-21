#include "Queue.h"

/**
 * Implement Queue constructor
 */
Queue::Queue() {
    /* YOUR CODE HERE */
    head = tail = NULL;
    numElements = 0;
}

/**
 * Implement the Queue destructor
 */
Queue::~Queue() {
    /* YOUR CODE HERE */
    Node* destructor;
    while(head != NULL)
    {
        destructor = head;
        head = head->next;
        delete(destructor);
        destructor = nullptr;
    }
    numElements = 0;
}

/**
 * Implement size() correctly
 */
unsigned int Queue::size() {
    /* YOUR CODE HERE */
    return numElements;
}

/**
 * Implement clear() correctly without memory leaks
 */
void Queue::clear() {
    /* YOUR CODE HERE */
    Node* destructor;
    while(head != NULL)
    {
        destructor = head;
        head = head->next;
        delete(destructor);
        destructor = nullptr;
    }
    numElements = 0;
} 

/**
 * Implement push() correctly
 */
void Queue::push(string s) {
    /* YOUR CODE HERE */
    Node *insertNode;
    insertNode = new Node(s);
    insertNode->data = s; 
    insertNode->next = NULL;
    if(head == NULL)
    {
        head = insertNode;
    }   
    else
    {
        tail->next = insertNode;
    }
    tail = insertNode;
    numElements++;
}

/**
 * Implement pop() correctly without memory leaks
 */
string Queue::pop() {
    /* YOUR CODE HERE */
    if(head != NULL)
    {
        Node *popNode = head;
        head = head->next;
        numElements--;
        string s = popNode->data;
        delete(popNode);
        popNode = nullptr;
        return s;
    }
    return 0;
}
