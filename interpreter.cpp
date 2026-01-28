//
//  interpreter.cpp
//  pySubInterpreter
//
//  Created by Caleb Su on 11/14/25.
//

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

#include "interpreter.h"

using namespace std;

using tokenType = pair<string, categoryType>;
using tokenLineType = vector<tokenType>;

Interpreter::Interpreter(LexicalAnalyzer& lex, ExpEvaluator& exp)
: lexAnalysis(lex),expEvaluation(exp),programCounter(0),shouldSkipBlock(false) {}

bool Interpreter::evaluatedCondition(const tokenLineType& tokens) {
    size_t start = 1;
    size_t end = tokens.size() - 2;
    if (tokens.size() < 4 || tokens[tokens.size() - 2]. first != ":") {
        throw runtime_error("Syntax error: If/While statement missing colon.");
    }
    tokenLineType conditionTokens;
    for (size_t i = start; i <= end; ++i) {
        conditionTokens.push_back(tokens[i]);
    }
    if (conditionTokens.empty()) {
        throw runtime_error("Syntax Error: If/While condition cannot be empty.");
    }
    try {
        int result = expEvaluation.evaluate(conditionTokens);
        return result != 0;
    } catch (const runtime_error& e) {
        throw;
    }
}

int Interpreter::findEndOfBlock(int startLine) {
    const auto& allTokens = lexAnalysis.getTokenInfo();
    if (static_cast<size_t>(startLine) >= allTokens.size() - 1) return static_cast<int>(allTokens.size()) - 1;
    size_t requiredIndentLevel = 0;
    bool hasRequiredIndent = false;
    if (static_cast<size_t>(startLine + 1) < allTokens.size() && !allTokens[startLine + 1].empty() && allTokens[startLine + 1][0].second == categoryType::INDENT) {
        requiredIndentLevel = allTokens[startLine + 1][0].first.length();
        hasRequiredIndent = true;
    } else {
        return startLine;
    }
    for (size_t i = static_cast<size_t>(startLine + 2); i < allTokens.size(); ++i) {
        const auto& lineTokens = allTokens[i];
        if (lineTokens.empty()) continue;

        size_t currentIndentLevel = 0;
        if (lineTokens[0].second == categoryType::INDENT) {
            currentIndentLevel = lineTokens[0].first.length();
        }

        if (hasRequiredIndent && currentIndentLevel < requiredIndentLevel) {
            return static_cast<int>(i) - 1;
        }
    }
    return static_cast<int>(allTokens.size()) - 1;
}

string Interpreter::getTokenString(const tokenLineType& tokens, size_t index){
    if (index < tokens.size()) {
        return tokens[index].first;
    }
    return "";
}

void Interpreter::checkToken(const tokenLineType& tokens, size_t index, const string& expectedValue, const string& errorMessage){
    if (getTokenString(tokens, index) !=  expectedValue) {
        throw runtime_error(errorMessage);
    }
}
void Interpreter::interpretIf(const tokenLineType& tokens) {
    bool condition = evaluatedCondition(tokens);
    int end = findEndOfBlock(programCounter);
    if (condition) {
        shouldSkipBlock = false;
    } else {
        shouldSkipBlock = true;
        programCounter = end;
    }
}
void Interpreter::interpretWhile(const tokenLineType& tokens) {
    bool condition = evaluatedCondition(tokens);
    if (condition) {
        return;
    } else {
        int end = findEndOfBlock(programCounter);
        programCounter = end; 
    }
}
void Interpreter::interpretComment(const tokenLineType& tokens) {
    
}

void Interpreter::interpretPrint(const tokenLineType& tokens) {
    if (tokens.size() < 4) {
        throw runtime_error("Syntax Error: Incomplete print statement.");
    }
    try {
        checkToken(tokens, 1, "(","Syntax Error: Expected '(' after 'print'.");
        checkToken(tokens, tokens.size() - 1, ")", "Syntax Error: Expected ')' at the end of the print statement.");
    } catch (const runtime_error& e) {
        throw;
    }
    for (size_t i = 2; i < tokens.size() -  1; ++i) {
        const auto& tokenPair = tokens[i];
        string token = tokenPair.first;
        categoryType category = tokenPair.second;
        if (category == categoryType::STRING_LITERAL) {
            cout << token.substr(1, token.length() - 2);
        } else if (category == categoryType::NUMERIC_LITERAL || category == categoryType::IDENTIFIER) {
            tokenLineType expressionTokens;
            size_t j = i;
            while (j < tokens.size() - 1 && getTokenString(tokens, j) != ",") {
                expressionTokens.push_back(tokens[j]);
                j++;
            }
            int result = expEvaluation.evaluate(expressionTokens);
            cout << result;
            i = j - 1;
        } else if (token == ",") {
            cout << "";
        } else {
            throw runtime_error("Syntax Error: Invalid token in print parameters: " + token);
        }
    }
    cout << endl;
}


void Interpreter::interpretInput(const tokenLineType& tokens) {
    if (tokens.size() < 9) {
        throw runtime_error("Syntax Error: Incomplete input statement.");
    }
    try {
        checkToken(tokens, 1, "=", "Syntax Error: Expected '=' in assignment/input statement.");
        checkToken(tokens, 2, "int", "Syntax Error: Expected 'int' in input statement.");
        checkToken(tokens, 3, "(", "Syntax Error: Expected '(' after 'int'.");
        checkToken(tokens, 4, "input", "Syntax Error: Expected 'input' keyword.");
        checkToken(tokens, 5, "(", "Syntax Error: Expected '(' after 'input'.");
        checkToken(tokens, 7, ")", "Syntax Error: Expected ')' after input prompt string.");
        checkToken(tokens, 8, ")", "Syntax Error: Expected final ')' for 'int()' call.");
    } catch (const runtime_error& e) {
        throw;
    }
    string varName = tokens[0].first;
    string promptString = tokens[6].first;
    
    if (tokens[0].second != categoryType::IDENTIFIER|| tokens[6].second != categoryType::STRING_LITERAL) {
        throw runtime_error("Syntax Error: Invalid identifier or prompt string in input statement.");
    }
    cout << promptString.substr(1, promptString.length() - 2);
    string inputLine;
    getline(cin, inputLine);
    try {
        int value = stoi(inputLine);
        expEvaluation.storeVariable(varName, to_string(value));
    } catch (const invalid_argument& e) {
        throw runtime_error("Runtime Error: Input value must be an integer.");
    }
}
void Interpreter::interpretAssignment(const tokenLineType& tokens) {
    if (tokens.size() < 3) {
        throw runtime_error("Syntax Error: Incomplete assignment statement.");
    }
    if (tokens.size() >=  5 && tokens[2].first == "int" && tokens[3].first == "(" && tokens[4].first == "input") {
        interpretInput(tokens);
        return;
    }
    try {
        if (tokens[0].second != categoryType::IDENTIFIER) {
            throw runtime_error("Syntax Error: Left side of assignment must be an identifier.");
        }
        checkToken(tokens, 1, "=", "Syntax Error: Expected '=' in assignment statement.");
    } catch (const runtime_error& e) {
        throw;
    }
    tokenLineType expressionTokens;
    for (size_t i = 2; i < tokens.size(); ++i) {
        expressionTokens.push_back(tokens[i]);
    }
    int result = expEvaluation.evaluate(expressionTokens);
    string varName = tokens[0].first;
    expEvaluation.storeVariable(varName, to_string(result));
}
void Interpreter::interpretLine(const tokenLineType& tokens) {
    if (tokens.empty()) {
        programCounter++;
        return;
    }
    if (shouldSkipBlock) {
        size_t currentIndent = (tokens[0].second == categoryType::INDENT) ? tokens[0].first.length() : static_cast<size_t>(0);
        if (currentIndent == static_cast<size_t>(0)) {
            shouldSkipBlock = false;
        } else {
            programCounter++;
            return;
        }
    }
    const auto& firstToken = tokens[0];
    string token = firstToken.first;
    categoryType category = firstToken.second;
    
    tokenLineType subTokens;
    if (firstToken.second == categoryType::INDENT && tokens.size() > 1) {
        const auto& nextToken = tokens[1];
        token = nextToken.first;
        category = nextToken.second;
        for (size_t i =1; i < tokens.size(); ++i) {
            subTokens.push_back(tokens[i]);
        }
    } else {
        subTokens = tokens;
    }
    try {
            if (token == "#") {
                interpretComment(tokens);
            } else if (token == "if") {
                interpretIf(tokens);
            } else if (token == "while") {
                interpretWhile(tokens);
            } else if (token == "print") {
                interpretPrint(subTokens);
            } else if (category == categoryType::IDENTIFIER && subTokens.size() > 1 && subTokens[1].first == "=") {
                interpretAssignment(subTokens);
            } else if (firstToken.second == categoryType::INDENT) {
                cerr << "Skipping indented line: Unrecognized block statement." << endl;
            } else {
                 cerr << "Skipping line: Unrecognized statement type: " << token << endl;
            }
        } catch (const runtime_error& e) {
            cerr << "Runtime Error on line " << programCounter + 1 << ": " << e.what() << endl;
        }
        programCounter++;
    }

