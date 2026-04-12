#ifndef ALGOS_REVERSEPOLISHNOTATION_H
#define ALGOS_REVERSEPOLISHNOTATION_H

#include <string>

class ReversePolishNotation {
private:
    static int getPriority(const std::string& ch);
    static bool isDegree(const std::string& op);
    static bool isFunction(const std::string& token);
    static bool isOperator(const std::string& ch);
    static bool isNumber(const std::string& token);

public:
    static void convert(const std::string& input);
};
#endif //ALGOS_REVERSEPOLISHNOTATION_H