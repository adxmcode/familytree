#ifndef FAMILYTREE_HPP
#define FAMILYTREE_HPP

using namespace std;

struct Node {
    std::string name;
    int height;
    Node* left;
    Node* right;

    Node(std::string theName) : name(theName), height(1), left(nullptr), right(nullptr) {}
};

class FamilyTree {
    private:
        Node* root;
        Node* NIL;

        int stringtoValue(const std::string& name);
        void leftRotate(Node*& x);
        void rightRotate(Node*& x);
        Node* insertHelper(Node* node, const std::string& theirName);
        Node* searchHelper(Node* node, std::string theirName);
        void inOrder(Node* x);
        void preOrder(Node* x);
        void postOrder(Node* x);

    public:
        FamilyTree();
        void insert(std::string theirName);
        Node* search(std::string theirName);
        void print();
};

#endif