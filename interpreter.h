//
//  interpreter.h
//  pySubInterpreter
//
//  Created by Caleb Su on 11/14/25.
//

#ifndef interpreter_h
#define interpreter_h

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include "lexanalyzer.h"
#include "expevaluator.h"

using namespace std;

class ExpEvaluator;
class LexicalAnalyzer;

class Interpreter {
public:
    Interpreter(LexicalAnalyzer& lex, ExpEvaluator& exp);
    void interpretLine(const tokenLineType& tokens);

private:
    LexicalAnalyzer& lexAnalysis;
    ExpEvaluator& expEvaluation;
    
    int programCounter;
    int blockEndLine;
    bool shouldSkipBlock;
    bool isExecutingLoop;
    
    void interpretComment(const tokenLineType& tokens);
    void interpretPrint(const tokenLineType& tokens);
    void interpretAssignment(const tokenLineType& tokens);
    void interpretInput(const tokenLineType& tokens);
    void interpretIf(const tokenLineType& tokens);
    void interpretWhile(const tokenLineType& tokens);
    
    int findEndOfBlock(int startLine);
    void executeBlock(int startLine,int endLine);
    bool evaluatedCondition(const tokenLineType& tokens);
    
    string getTokenString(const tokenLineType& tokens, size_t index);
    void checkToken(const tokenLineType& tokens, size_t index, const string& expectedValue, const string& errorMessage);
};

#endif
