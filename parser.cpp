#include "parser.h"
#include <iostream>
#include <fstream>

using namespace std;

Node* TreeParser::parseAlgorithm(const string& str) {
    string numString;
    if (position >= str.length() || str[position] != '(') {
        return nullptr;
    }

    position++; // skip ')'
    if (position >= str.length()) {
        cout << "Error. The expression ended abruptly. " << endl;
    }

    while (position < str.length() && isspace(str[position])) {
        position++;
    }
    if (position >= str.length() || !isdigit(str[position])) {
        cout << "Error. Inccorect symbol. " << endl;
    }

    while (position < str.length() && isdigit(str[position])) { // find root
        numString += str[position];
        position++;
    }

    int value = stoi(numString); // turn a number string into an integer
    Node* node = new Node(value);

    while (position < str.length() && isspace(str[position])) {
        position++; // skip all spaces to find new number
    }

    if (position < str.length() && str[position] == '(') {
        node->left = parseAlgorithm(str);
    }

    while (position < str.length() && isspace(str[position])) {
        position++;
    }

    if (position < str.length() && str[position] == '(') {
        node->right = parseAlgorithm(str);
    }

    while (position < str.length() && isspace(str[position])) {
        position++;
    }

    if (position >= str.length() || str[position] != ')') {
        cout << "Error. The closing bracket was expected. " << endl;
    }

    position++; // skip ')'

    return node;
}

Node* TreeParser::parse(const string& str) {
    Node* root = parseAlgorithm(str);

    if (position < str.length()) {
        cout << "Incorrect input." << endl;
    }
    return root;
};

Node* loadFromFile(const string& fileName) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "File could not be opened." << endl;
    }

    string line;
    getline(file, line);
    file.close();

    TreeParser parser;
    return parser.parse(line);
};

void createTreeFile() {
    string filename = "example.txt";
    string bracketNotation;

    cout << "Enter a Bracket Notation: " << endl;
    cin.ignore();
    getline(cin, bracketNotation);

    ofstream file(filename);
    if (file.is_open()) {
        file << bracketNotation;
        file.close();
        cout << "File created successfully." << endl;
    }
    else {
        cout << "Error. File could not be created." << endl;
    }
}
