#include <iostream>
#include <algorithm>
#include "FamilyTree.hpp"

using namespace std;

//private fns here
int FamilyTree::stringtoValue(const std::string& name) {
    int value = 0;
    for (int i = 0; i < name.length(); i++) {
        char c = toupper(name[i]);
        if (c >= 'A' && c <= 'Z') {
            value += c - 'A' + 1;
        }
    }
    return value;
}

//printing functions
void FamilyTree::inOrder(Node* x) {
    if (x == nullptr) {
        return;
    }

    inOrder(x->left);
    std::cout << x->name << " (" << stringtoValue(x->name) << ") ";
    inOrder(x->right);
}

void FamilyTree::preOrder(Node* x) {
    if (x == nullptr) {
        return;
    }

    std::cout << x->name << " (" << stringtoValue(x->name) << ") ";
    preOrder(x->left);
    preOrder(x->right);
}

void FamilyTree::postOrder(Node* x) {
    if (x == nullptr) {
        return;
    }

    postOrder(x->left);
    postOrder(x->right);
    std::cout << x->name << " (" << stringtoValue(x->name) << ") ";
}

//helper functions
void FamilyTree::leftRotate(Node*& x) {
    Node* r = x->right;
    x->right = r->left;
    r->left = x;
    x = r;
}

void FamilyTree::rightRotate(Node*& x) {
    Node* l = x->right;
    x->right = l->left;
    l->left = x;
    x = l;
}

Node* FamilyTree::insertHelper(Node* node, const std::string& theirName) {
    //Inserting the name itself
    if (node == nullptr) {
        Node* newNode = new Node(theirName);
        newNode->left = newNode->right = nullptr;
        return newNode;
    }

    int valNew = stringtoValue(theirName);
    int valNode = stringtoValue(node->name);

    if (valNew < valNode) {
        node->left = insertHelper(node->left, theirName);
    } else if (valNew > valNode) {
        node->right = insertHelper(node->right, theirName);
    }

    //Fixing the violations if there are any
    if (node->left && stringtoValue(node->left->name) > valNode) {
        std::swap(node->name, node->left->name);
    }
    if (node->right && stringtoValue(node->right->name) < valNode) {
        std::swap(node->name, node->right->name);
    } 

    return node;
}

Node* FamilyTree::searchHelper(Node* node, std::string theirName) {
    if (node == NIL) {
        return NIL;
    }

    int target = stringtoValue(theirName);
    int current = stringtoValue(node->name);

    if (target == current) {
        return node;
    } else if (target < current) {
        return searchHelper(node->left, theirName);
    } else {
        return searchHelper(node->right, theirName);
    }
}

//public fns here
FamilyTree::FamilyTree(){
    root = nullptr;
}

void FamilyTree::insert(std::string theirName){
    root = insertHelper(root, theirName);
}

Node* FamilyTree::search(std::string theirName){
    return searchHelper(root, theirName);
}

void FamilyTree::print(){
    std::cout << "IN-ORDER:" << std::endl;
    inOrder(root);
    std::cout << "\nPRE-ORDER:" << std::endl;
    preOrder(root);
    std::cout << "\nPOST-ORDER:" << std::endl;
    postOrder(root);
}