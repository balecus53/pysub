//
//  expevaluator.h
//  pySubInterpreter
//
//  Created by Caleb Su on 9/24/25.
//

#ifndef expevaluator_h
#define expevaluator_h

#include <string>
#include <vector>
#include <map>
#include <stack>
#include "lexanalyzer.h"

using namespace std;

class LexicalAnalyzer;

class ExpEvaluator {
public:
    void clearSymbolTable();
    void storeVariable(const string& variable, const string& value);
    int evaluate(tokenLineType& infixTokens);
    void displaySymbolTable();
    std::string getVariablevalue(const string& variable);
    
private:
    typedef map<string, string> symbolTableType;
    symbolTableType symbolTable;
    int getPrecedence(const std::string& op);
    tokenLineType infixToPostfix(tokenLineType& infixTokens);
    int evaluatePostfix(tokenLineType& postfixTokens);
    bool isOperator(const std::string& token);
};

#endif

