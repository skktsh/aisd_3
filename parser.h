#ifndef AISD_3_TEST_PARSER_H
#define AISD_3_TEST_PARSER_H

#include "binaryTree.h"
#include <string>

using namespace std;

Node* loadFromFile(const string& fileName);
void createTreeFile();

class TreeParser {
    public:
    Node* parse(const std::string& str);
    private:
    int position = 0;
    Node* parseAlgorithm(const string& str);
};


#endif //AISD_3_TEST_PARSER_H