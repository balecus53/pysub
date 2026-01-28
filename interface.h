#ifndef INTERFACE_H
#define INTERFACE_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "lexanalyzer.h"
#include "expevaluator.h"
#include "interpreter.h"


// Prevents naming conflicts with other libraries
using namespace std;

// Class definition for the PySub interpreter interface
class Interface {
public:
    Interface():pysubi(lexAnalysis, expEvaluation) {}
    // Public method to start the interactive interface
    void startInterface();

private:
    // Private data structure to hold the program code lines
    typedef vector<string> programType;
    programType programCode;
    LexicalAnalyzer lexAnalysis;
    ExpEvaluator expEvaluation;
    Interpreter pysubi;

    // Private helper methods for command handling
    void showHelp(const string& command = "");
    void readProgram(const string& filename);
    void showProgram();
    void clearProgram();
    void processCommand(string input);
    bool inBlockMode = false;
    std::vector<std::string> interactiveBlockLines;
    void executeScriptMode();
    void handleInteractiveBlock(const std::string& input);

    // Private utility method to trim whitespace from user input
    string trim(const string& s);
};

#endif // INTERFACE_H
