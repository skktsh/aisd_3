#include "parser.h"
#include "binaryTree.h"
#include "AVLTree.h"
#include <string>
#include <iostream>

using namespace std;

void collectTreeValues(Node* node, AVLTree& tree) {
    if (node) {
        tree.insert(node->data);
        collectTreeValues(node->left, tree);
        collectTreeValues(node->right,tree);
    }
};

void menu() {
    cout << "Choose an option:" << endl;
    cout << "1. Create a new file and enter a Bracket Notation." << endl;
    cout << "2. Read a Bracket Notation from a preexisting file. " << endl;
}

void menuAVLActions() {
    cout << "Choose an action with AVLTree:" << endl;
    cout << "1. Insert a new element; " << endl;
    cout << "2. Delete an element; " << endl;
    cout << "3. Find an element in a tree; " << endl;
}

int main() {
    Node* root = nullptr;
    while (true) {
        menu();

        int choice;
        cin >> choice;

        if (choice == 1) {
            createTreeFile();
            root = loadFromFile("example.txt");
        }
        else if (choice == 2) {
            root = loadFromFile("example.txt");
        }

        BinaryTree binaryTree;
        binaryTree.root = root;
        AVLTree avlTree;

        if (root) {
            cout << "The Binary Tree was succesfully uploaded. " << endl;

            binaryTree.preOrderTraversalShow();

            collectTreeValues(binaryTree.root, avlTree);

            cout << endl << "AVLTree was successfully build from Binary Tree" << endl;
            avlTree.inOrderTraversalShow();
            avlTree.postOrderTraversalShow();
            avlTree.preOrderTraversalShow();
            avlTree.levelOrderTraversalShow();
        }

        if (choice == 3) {

        }
        bool actionSwitch = true;

        do {
            menuAVLActions();
            int choiceChange;
            cin >> choiceChange;
            if (choiceChange == 1) {
                int newElement;
                cout << "Enter an element you want to enter: " << endl;
                cin >> newElement;

                avlTree.insert(newElement);
                cout << "A new AVLTree (preorder traversal): " << endl;
                avlTree.preOrderTraversalShow();
            }
            if (choiceChange == 2) {
                int elementToDelete;
                cout << "Enter an element you want to delete: " << endl;
                cin >> elementToDelete;

                avlTree.remove(elementToDelete);
                cout << "The AVLTree after deleting: " << endl;
                avlTree.preOrderTraversalShow();
            }
            if (choiceChange == 3) {
                int elementToFind;
                cout << "Enter an element you want to find: " << endl;
                cin >> elementToFind;

                if (avlTree.find(elementToFind)) {
                    cout << "The element was succesfully found in the AVLTree" << endl;
                }
                else {
                    cout << "There is no such element in the tree" << endl;
                }

            }

            int continueChoice;
            cout << "Do you want to choose again? (0 - no, 1 - yes) ";
            cin >> continueChoice;

            if (continueChoice == 0) {
                actionSwitch = false;
            }
            else if (continueChoice == 1) {
                actionSwitch = true;
            }
        } while (actionSwitch);
    }
}