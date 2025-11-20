#include "binaryTree.h"
#include <iostream>

using namespace std;

BinaryTree::BinaryTree() {
    root = nullptr;
}

BinaryTree::~BinaryTree() {
    deleteTree(root);
}

void BinaryTree::deleteTree(Node* node) {
    if (node) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}

void BinaryTree::visitNode(Node* node) {
    cout << node->data << " ";
}

void BinaryTree::preOrderTraversal(Node* node) {
    if (node) {
        visitNode(node);
        preOrderTraversal(node->left);
        preOrderTraversal(node->right);
    }
}

void BinaryTree::preOrderTraversalShow() {
    cout << "Preorder Traversal: ";
    preOrderTraversal(root);
    cout << endl;
}



