#include "ReversePolishNotation.h"
#include <iostream>
#include <sstream>
#include "DoubleLinkedList.h"
#include "Stack.h"
using namespace std;
int ReversePolishNotation::getPriority(const string& ch) {
    if (ch == "+" || ch == "-") return 1;
    if (ch == "*" || ch == "/") return 2;
    if (ch == "^") return 3;
    return 0;
}

bool ReversePolishNotation::isDegree(const string& ch) {
    return ch == "^";
}

bool ReversePolishNotation::isFunction(const string& ch) {
    return ch == "sin" || ch == "cos";
}

bool ReversePolishNotation::isOperator(const string& ch) {
    return ch == "+" || ch == "-" || ch == "*" || ch == "/" || ch == "^";
}

bool ReversePolishNotation::isNumber(const string& ch) {
    if (ch.empty()) {
        return false;
    }
    for (char c : ch) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

void ReversePolishNotation::convert(const string& input) {
    DoubleLinkedList<string> inputCharacters;
    string current;

    for (int i = 0; i < input.length(); i++) {
        char ch = input[i];

        if (ch == ' ') {
            if (!current.empty()) {
                inputCharacters.add(current);
                current.clear();
            }
        }
        else if (isdigit(ch)){
            current += ch;
        }
        else if (isalpha(ch)) {
            current += ch;
        }
        else {
            if (!current.empty()) {
                inputCharacters.add(current);
                current.clear();
            }
            string op(1, ch);
            inputCharacters.add(op);
        }
    }

    if (!current.empty()) {
        inputCharacters.add(current);
    }

    DoubleLinkedList<string> outputList;
    Stack<string> chStack;

    int chSize = inputCharacters.getSize();
    for (int i = 0; i < chSize; i++) {
        string ch = inputCharacters.get(i);

        if (isNumber(ch)) {
            outputList.add(ch);
        }
        else if (isFunction(ch)) {
            chStack.push(ch);
        }
        else if (isOperator(ch)) {
            while (!chStack.isEmpty() &&
                   isOperator(chStack.peek()) &&
                   (getPriority(chStack.peek()) > getPriority(ch) ||
                    (getPriority(chStack.peek()) == getPriority(ch) && !isDegree(ch)))) {
                outputList.add(chStack.pop());
            }
            chStack.push(ch);
        }
        else if (ch == "(") {
            chStack.push(ch);
        }
        else if (ch == ")") {
            while (!chStack.isEmpty() && chStack.peek() != "(") {
                outputList.add(chStack.pop());
            }
            if (!chStack.isEmpty()) {
                chStack.pop();
            }
            if (!chStack.isEmpty() && isFunction(chStack.peek())) {
                outputList.add(chStack.pop());
            }
        }
    }

    while (!chStack.isEmpty()) {
        outputList.add(chStack.pop());
    }

    int size = outputList.getSize();
    for (int i = 0; i < size; i++) {
        cout << outputList.get(i) << " ";
    }
    cout << endl;
}