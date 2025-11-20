#ifndef AISD_3_BINARYTREE_H
#define AISD_3_BINARYTREE_H

struct Node {
    int data;
    Node *left;
    Node *right;

    Node(int key) {
        data = key;
        left = nullptr;
        right = nullptr;
    }
};

class BinaryTree {
public:
    Node* root;

    BinaryTree();
    ~BinaryTree();

    void deleteTree(Node* node);
    void visitNode(Node* node);
    void preOrderTraversal(Node* node); // first visit the node, then traverse its left subtree, then traverse its right subtree
    void preOrderTraversalShow();
};

#endif //AISD_3_BINARYTREE_H