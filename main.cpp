#include <iostream>
#include <string>
#include "FamilyTree.hpp"

using namespace std;

int main() {
    std::string inputName;
    FamilyTree myTree;

    while(!cin.eof()) {
        cin >> inputName;
        myTree.insert(inputName);
    }

    myTree.print();
    std::cout << std::endl;
}