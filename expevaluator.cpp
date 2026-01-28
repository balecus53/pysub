#include "expevaluator.h"
#include <iostream>
#include <stdexcept>
#include <cmath> // For fmod
#include <set> // Added to use a set for a more robust isOperator check

using namespace std;

// --- Helper Functions ---

bool ExpEvaluator::isOperator(const string& token) {
    static const set<string> operators = {
        "+", "-", "*", "/", "%",
        "<", "<=", ">", ">=", "==", "!=",
        "and", "or", "not"
    };
    return operators.count(token) > 0;
}

int ExpEvaluator::getPrecedence(const string& op) {
    if (op == "*" || op == "/" || op == "%") return 5;
    if (op == "+" || op == "-") return 4;
    if (op == "<" || op == "<=" || op == ">" || op == ">=" || op == "==" || op == "!=") return 3;
    if (op == "not") return 2;
    if (op == "and") return 1;
    if (op == "or") return 0;
    return -1; // For non-operators
}

// --- Symbol Table Functions ---

void ExpEvaluator::clearSymbolTable() {
    symbolTable.clear();
}

void ExpEvaluator::storeVariable(const string& variable, const string& value) {
    symbolTable[variable] = value;
}

string ExpEvaluator::getVariablevalue(const string& variable) {
    if (symbolTable.count(variable)) {
        return  symbolTable.at(variable);
    }
    return "";
}

void ExpEvaluator::displaySymbolTable() {
    if (symbolTable.empty()) {
        cout << "Symbol Table is empty." << endl;
        return;
    }
    cout << "--- Symbol Table --" << endl;
    for (const auto& pair : symbolTable) {
        cout << pair.first << " = " << pair.second << endl;
    }
    cout << "--------------------" << endl;
}

// --- Infix to Postfix Conversion ---

tokenLineType ExpEvaluator::infixToPostfix(tokenLineType& infixTokens) {
    tokenLineType postfixTokens;
    stack<string> opStack;

    for (const auto& tokenPair : infixTokens) {
        string token = tokenPair.first;
        categoryType category = tokenPair.second;
        
        if (category == categoryType::NUMERIC_LITERAL || category == categoryType::IDENTIFIER) {
            postfixTokens.push_back(tokenPair);
        } else if (category == categoryType::LEFT_PAREN) {
            opStack.push(token);
        } else if (category == categoryType::RIGHT_PAREN) {
            while (!opStack.empty() && opStack.top() != "(") {
                postfixTokens.push_back({opStack.top(), categoryType::UNKNOWN});
                opStack.pop();
            }
            if (!opStack.empty() && opStack.top() == "(") {
                opStack.pop();
            } else {
                throw runtime_error("Invalid expression: Mismatched parenthese (missing '(').");
            }
        } else if (isOperator(token)) {
            while (!opStack.empty() && opStack.top() != "(" && getPrecedence(opStack.top()) >= getPrecedence(token)) {
                postfixTokens.push_back({opStack.top(), categoryType::UNKNOWN});
                opStack.pop();
            }
            opStack.push(token);
        } else {
            throw runtime_error("Invalid token in expression: " + token);
        }
    }

    while (!opStack.empty()) {
        if (opStack.top() == "(") {
            throw runtime_error("Invalid expression: Mismatched parenthese (missing ')').");
        }
        postfixTokens.push_back({opStack.top(), categoryType::UNKNOWN});
        opStack.pop();
    }

    return postfixTokens;
}

// --- Postfix Evaluation ---

int ExpEvaluator::evaluatePostfix(tokenLineType& postfixTokens) {
    stack<int> operandStack;
    
    for (const auto& tokenPair : postfixTokens) {
        string token = tokenPair.first;
        categoryType category = tokenPair.second;
        
        if (category == categoryType::NUMERIC_LITERAL) {
            try {
                operandStack.push(stoi(token));
            } catch (const invalid_argument& e) {
                throw runtime_error("Invalid numeric literal: " + token);
            }
        }
        else if (category == categoryType::IDENTIFIER) {
            string valueStr = getVariablevalue(token);
            if (valueStr.empty()) {
                throw runtime_error("Uninitialized identifier used in expression: " + token);
            }
            operandStack.push(stoi(valueStr));
        }
        else if (isOperator(token)) {
            if (token == "not") {
                 if (operandStack.empty()) {
                    throw runtime_error("Invalid expression: insufficient operands for unary operator 'not'");
                }
                int operand = operandStack.top(); operandStack.pop();
                operandStack.push(!operand);
            } else {
                if (operandStack.size() < 2) {
                    throw runtime_error("Invalid expression: insufficient operands for operator " + token);
                }
                int operand2 = operandStack.top(); operandStack.pop();
                int operand1 = operandStack.top(); operandStack.pop();
                int result;

                if (token == "+") result = operand1 + operand2;
                else if (token == "-") result = operand1 - operand2;
                else if (token == "*") result = operand1 * operand2;
                else if (token == "/") {
                    if (operand2 == 0) throw runtime_error("Division by zero");
                    result = operand1 / operand2;
                }
                else if (token == "%") {
                    if (operand2 == 0) throw runtime_error("Modulo by zero");
                    result = static_cast<int>(fmod(operand1, operand2));
                }
                else if (token == "<") result = (operand1 < operand2);
                else if (token == "<=") result = (operand1 <= operand2);
                else if (token == ">") result = (operand1 > operand2);
                else if (token == ">=") result = (operand1 >= operand2);
                else if (token == "==") result = (operand1 == operand2);
                else if (token == "!=") result = (operand1 != operand2);
                else if (token == "and") result = (operand1 && operand2);
                else if (token == "or") result = (operand1 || operand2);
            
                operandStack.push(result);
            }
        }
    }

    if (operandStack.size() != 1) {
        throw runtime_error("Invalid expression: too many operands or too few operators.");
    }
    return operandStack.top();
}

int ExpEvaluator::evaluate(tokenLineType& infixTokens) {
    try {
        tokenLineType postfixTokens = infixToPostfix(infixTokens);
        return evaluatePostfix(postfixTokens);
    } catch (const runtime_error& e) {
        cerr << "Error: " << e.what() << endl;
        return 0;
    }
}
