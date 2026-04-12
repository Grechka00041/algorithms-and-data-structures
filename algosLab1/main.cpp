#include "ReversePolishNotation.h"
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;
int main() {
    SetConsoleOutputCP(CP_UTF8);
    ReversePolishNotation expression;
    string input;
    char choice;
    while (true) {
        cout << "Введите выражение (для выхода нажмите e): ";
        getline(cin, input);
        if (input == "e" || input == "E") {
            break;
        }
        expression.convert(input);
    }

    return 0;
}