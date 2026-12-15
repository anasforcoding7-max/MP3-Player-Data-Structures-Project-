#include "input.h"

#include <iostream>
#include <limits>

using namespace std;

int readNumber(const string& prompt) {
    cout << prompt;
    int number;
    if (cin >> number) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return number;
    }
    if (cin.eof()) return 0;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a number.\n";
    return -1;
}

bool readLine(const string& prompt, string& value) {
    cout << prompt;
    return static_cast<bool>(getline(cin, value));
}