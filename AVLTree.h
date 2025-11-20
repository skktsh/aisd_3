#ifndef AISD_3_AVLTREE_H
#define AISD_3_AVLTREE_H

struct AVLNode {
    int data;
    AVLNode *left;
    AVLNode *right;

    int height;
    AVLNode(int key) {
        data = key;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVLTree {
public:
    AVLNode *root;

    AVLTree();
    ~AVLTree();

    void deleteTree(AVLNode* node);
    AVLNode* insertNode(AVLNode* node, int data);
    AVLNode* removeNode(AVLNode* node, int data);
    AVLNode* findNode(AVLNode* node, int data);

    void insert(int data);
    void remove(int data);
    bool find(int data);
    void visit(AVLNode* node);

    AVLNode* balance(AVLNode* node);
    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    void updateHeight(AVLNode* node);
    AVLNode* rotateRight(AVLNode* node);
    AVLNode* rotateLeft(AVLNode* node);
    AVLNode* findMinNode(AVLNode* node);

    void inOrderTraversal();
    void preOrderTraversal();
    void postOrderTraversal();
    void levelOrderTraversal();

    void inOrderTraversalShow();
    void preOrderTraversalShow();
    void postOrderTraversalShow();
    void levelOrderTraversalShow();
};

#endif //AISD_3_AVLTREE_H