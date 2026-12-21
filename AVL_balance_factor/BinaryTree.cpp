#include "BinaryTree.h"
#define BALANCE
int balance(BinaryTree::Node*);
#define HEIGHT 
int height(BinaryTree:: Node*);
#define FILL 
unordered_map<int,int> fill(unordered_map<int, int> &m, BinaryTree::Node*);

unordered_map<int,int> BinaryTree::balanceFactors() {
    unordered_map<int, int> *m = new unordered_map<int, int>();
    return fill(*m, root);
}
unordered_map<int, int> fill(unordered_map<int, int> &m, BinaryTree::Node* n) {
    if(n == nullptr)
    {
        return m;
    }
    m.insert({n->label, balance(n)});
    fill(m, n->leftChild);
    fill(m, n->rightChild);
    return m;
}
int balance(BinaryTree::Node* node) {
    return (height(node->rightChild) - height(node->leftChild));
}
int height(BinaryTree::Node* n) {
    if(n == nullptr)
    return 0;
    return max(height(n->leftChild), height(n->rightChild)) + 1;
}
