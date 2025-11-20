#include "AVLTree.h"
#include "stack.h"
#include "queue.h"
#include <iostream>
#include "iomanip"

using namespace std;

AVLTree::AVLTree() {
    root = nullptr;
}

AVLTree::~AVLTree() {
    deleteTree(root);
}

void AVLTree::deleteTree(AVLNode* node) {
    if (node) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}

int AVLTree::getHeight(AVLNode* node) {
    return node ? node->height : 0;
}

int AVLTree::getBalance(AVLNode* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void AVLTree::updateHeight(AVLNode *node) {
    if (node) {
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        node->height = max(leftHeight, rightHeight) + 1;
    }
}

AVLNode *AVLTree::rotateLeft(AVLNode *node) {
    AVLNode* temp = node->right;
    AVLNode* tempLeftSubtree = temp->left;

    temp->left = node;
    node->right = tempLeftSubtree;

    updateHeight(node);
    updateHeight(temp);

    return temp;
}

AVLNode *AVLTree::rotateRight(AVLNode *node) {
    AVLNode* temp = node->left;
    AVLNode* tempRightSubtree = temp->right;

    temp->right = node;
    node->left = tempRightSubtree;

    updateHeight(node);
    updateHeight(temp);

    return temp;
}

AVLNode *AVLTree::balance(AVLNode *node) {
    updateHeight(node);

    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }

    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}


AVLNode *AVLTree::insertNode(AVLNode *node, int data) {
    if (!node) {
        return new AVLNode(data);
    }

    if (data < node->data) {
        node->left = insertNode(node->left, data);
    }

    else if (data > node->data) {
        node->right = insertNode(node->right, data);
    }

    else {
        return node;
    }

    return balance(node);
}

AVLNode *AVLTree::findMinNode(AVLNode *node) {
    AVLNode* curr = node;

    while (curr->left) {
        curr = curr->left;
    }

    return curr;
}


AVLNode *AVLTree::removeNode(AVLNode *node, int data) {
    if (!node) {
        return node;
    }

    if (data < node->data) {
        node->left = removeNode(node->left, data);
    }

    else if (data > node->data) {
        node->right = removeNode(node->right, data);
    }

    else {
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            if (!temp) {
                temp = node;
                node = nullptr;
            }

            else {
                *node = *temp;
            }

            delete temp;
        }

        else {
            AVLNode* temp = findMinNode(node->right);
            node->data = temp->data;
            node->right = removeNode(node->right, temp->data);
        }
    }

    if (!node) {
        return node;
    }

    return balance(node);
}


AVLNode *AVLTree::findNode(AVLNode *node, int data) {
    if (!node || node->data == data) {
        return node;
    }

    if (data < node->data) {
        return findNode(node->left, data);
    }

    else {
        return findNode(node->right, data);
    }
}

void AVLTree::insert(int data) {
    root = insertNode(root, data);
}

void AVLTree::remove(int data) {
    root = removeNode(root, data);
}

bool AVLTree::find(int data) {
    return findNode(root, data) != nullptr;
}

void AVLTree::visit(AVLNode *node) {
    cout << node->data << " ";
}

void AVLTree::inOrderTraversal() {
    if (!root) {
        return;
    }

    Stack<AVLNode *> stack;
    AVLNode* curr = root;

    while (curr || !stack.isEmpty()) {
        while (curr) {
            stack.push(curr);
            curr = curr->left;
        }
        curr = stack.getValue();
        stack.pop();
        visit(curr);
        curr = curr->right;
    }
}

void AVLTree::preOrderTraversal() {
    if (!root) {
        return;
    }

    Stack<AVLNode *> stack;
    stack.push(root);

    while (!stack.isEmpty()) {
        AVLNode* curr = stack.getValue();
        stack.pop();
        visit(curr);

        if (curr->right) {
            stack.push(curr->right);
        }
        if (curr->left) {
            stack.push(curr->left);
        }
    }
}

void AVLTree::postOrderTraversal() {
    if (!root) {
        return;
    }

    Stack<AVLNode *> stackOne;
    Stack<AVLNode *> stackTwo;

    stackOne.push(root);

    while (!stackOne.isEmpty()) {
        AVLNode* curr = stackOne.getValue();
        stackOne.pop();
        stackTwo.push(curr);

        if (curr->left) {
            stackOne.push(curr->left);
        }
        if (curr->right) {
            stackOne.push(curr->right);
        }
    }

    while (!stackTwo.isEmpty()) {
        visit(stackTwo.getValue());
        stackTwo.pop();
    }
}

void AVLTree::levelOrderTraversal() {
    if (!root) {
        return;
    }

    Queue<AVLNode *> queue;
    queue.enqueue(root);

    while (!queue.isEmpty()) {
        AVLNode* curr = queue.getFront();
        queue.dequeue();
        visit(curr);

        if (curr->left) {
            queue.enqueue(curr->left);
        }

        if (curr->right) {
            queue.enqueue(curr->right);
        }
    }
}

void AVLTree::inOrderTraversalShow() {
    cout << "Inorder Traversal: ";
    inOrderTraversal();
    cout << endl;
}

void AVLTree::preOrderTraversalShow() {
    cout << "Preorder Traversal: ";
    preOrderTraversal();
    cout << endl;
}

void AVLTree::postOrderTraversalShow() {
    cout << "Postorder Traversal: ";
    postOrderTraversal();
    cout << endl;
}

void AVLTree::levelOrderTraversalShow() {
    cout << "Level Order Traversal: ";
    levelOrderTraversal();
    cout << endl;
}





