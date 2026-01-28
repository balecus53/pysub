#include "interface.h"
#include <cctype> // For std::isspace
#include "lexanalyzer.h"

// --- Helper Functions ---

/**
 * @brief Trims leading and trailing whitespace from a string.
 * @param s The string to trim.
 * @return The trimmed string.
 */
string Interface::trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\n\r\f\v");
    if (string::npos == start) {
        return s;
    }
    size_t end = s.find_last_not_of(" \t\n\r\f\v");
    return s.substr(start, end - start + 1);
}

/**
 * @brief Displays help information or enters the help utility.
 * @param command The command to get help for. If empty, enters the help utility.
 */
void Interface::showHelp(const string& command) {
    if (command.empty()) {
        string helpInput;
        cout << "Entering help utility. Type 'exit' to return to the main prompt." << endl;
        while (true) {
            cout << "help> ";
            getline(cin, helpInput);
            helpInput = trim(helpInput);
            
            if (helpInput == "exit") {
                break;
            } else if (helpInput == "commands") {
                cout << "Available commands: quit, help, read, show, clear, exit" << endl;
            } else if (helpInput == "quit" || helpInput == "help" || helpInput == "read" || helpInput == "show" || helpInput == "clear") {
                showHelp(helpInput);
            } else {
                cout << "Invalid command in help utility. Type 'commands' for a list." << endl;
            }
        }
    } else {
        if (command == "quit") {
            cout << "quit or quit(): Exits the interpreter interface." << endl;
        } else if (command == "help") {
            cout << "help or help(<command>): Enters the help utility or displays a description of the specified command." << endl;
        } else if (command == "read") {
            cout << "read(<filename>.py): Clears the current program and reads lines from the specified file." << endl;
        } else if (command == "show") {
            cout << "show or show(): Displays the lines of the currently loaded program with line numbers." << endl;
        } else if (command == "clear") {
            cout << "clear or clear(): Deletes all lines of the currently loaded program." << endl;
        } else if (command == "tokens") {
            cout << "show(tokens): Displayes the tokens and categories of the currently loaded program." << endl;
        } else {
            cout << "Unknown command: " << command << endl;
        }
    }
}

/**
 * @brief Reads a PySub program from a file into the programCode vector.
 * @param filename The name of the file to read.
 */
void Interface::readProgram(const string& filename) {
    if (filename.empty()) {
        cout << "Error: 'read' command requires a filename parameter." << endl;
        return;
    }

    if (filename.length() < 3 || filename.substr(filename.length() - 3) != ".py") {
        cout << "Error: The file must have a '.py' extension." << endl;
        return;
    }

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file '" << filename << "'." << endl;
        return;
    }

    // Clear existing program code
    programCode.clear();
    lexAnalysis.clearTokens();
    string line;
    while (getline(file, line)) {
        programCode.push_back(line);
    }
    file.close();
    lexAnalysis.generateTokens(programCode);
    cout << "Program '" << filename << "' loaded successfully." << endl;
}

/**
 * @brief Displays the lines of the currently loaded program with line numbers.
 */
void Interface::showProgram() {
    if (programCode.empty()) {
        cout << "No program lines to display." << endl;
        return;
    }
    for (size_t i = 0; i < programCode.size(); ++i) {
        cout << i + 1 << ": " << programCode[i] << endl;
    }
}

/**
 * @brief Clears all lines from the programCode vector.
 */
void Interface::clearProgram() {
    programCode.clear();
    lexAnalysis.clearTokens();
    expEvaluation.clearSymbolTable();
    cout << "Program code cleared." << endl;
}

/**
 * @brief Processes a user-entered command.
 * @param input The command string from the user.
 */
void Interface::processCommand(string input) {
    input = trim(input);
    if (input.empty()) {
        return;
    }

    // Handle commands with parameters
    if (input.find("read(") == 0 && input.back() == ')') {
        string filename = input.substr(5, input.length() - 6);
        filename = trim(filename);
        readProgram(filename);
        return;
    } else if (input.find("help(") == 0 && input.back() == ')') {
        string command = input.substr(5, input.length() - 6);
        command = trim(command);
        showHelp(command);
        return;
    } else if (input == "show(tokens)") {
        lexAnalysis.displayTokens();
        return;
    }
    else if (input == "show(variables)") {
        expEvaluation.displaySymbolTable();
        return;
    }

    // Handle simple commands
    if (input == "quit" || input == "quit()") {
        cout << "Exiting PySub interpreter." << endl;
        exit(0);
    } else if (input == "help" || input == "help()") {
        showHelp();
    } else if (input == "show" || input == "show()") {
        showProgram();
    } else if (input == "clear" || input == "clear()") {
        clearProgram();
    }
    else if (input == "run" || input == "run()") {
        if (programCode.empty()) {
            cout << "No program loaded. Use 'read(<filename>)' first." << endl;
            return;
        }
        cout << "--- Running Program ---" << endl;
        lexAnalysis.clearTokens();
        lexAnalysis.generateTokens(programCode);
        executeScriptMode();
        cout << "--- Program Finished ---" << endl;
    }
    else if (input.size() >= 4 && (input.substr(0, 3) == "if " || input.substr(0, 6) == "while ")) {
            if (input.back() != ':') {
                 cout << "Syntax Error: If/While statement must end with ':'." << endl;
                 return;
            }
            inBlockMode = true;
            interactiveBlockLines.push_back(input);
        }
    
    else {
        // You'll need to create a temporary lexical analyzer to tokenize the single line
        // A simple way is to pass the input string directly to a tokenizer function.
        vector<string> singleLineProgram = {input};
        lexAnalysis.generateTokens(singleLineProgram);
        tokenLineType expressionTokens = lexAnalysis.getTokensForSingleLine();

        if (!expressionTokens.empty()) {
            int result = expEvaluation.evaluate(expressionTokens);
            cout << result << endl;
        } else {
            cout << "Invalid expression." << endl;
        }
    }
}
// --- Main Interface Function ---

/**
 * @brief Starts the main interactive loop for the PySub interpreter interface.
 */
void Interface::startInterface() {
    string input;
    cout << "PySub Interpreter Interface" << endl;
    cout << "Type 'help' for a list of commands." << endl;
    while (true) {
        if (inBlockMode) {
            cout << "..." << flush;
        } else {
            cout << ">>>" << flush;
        }
        if (!getline(cin, input)) {
            break;
        }
        if (inBlockMode) {
            handleInteractiveBlock(input);
        } else {
            processCommand(input);
        }
    }
}

void Interface::handleInteractiveBlock(const std::string& input) {
    std::string trimmedInput = trim(input);
    if (trimmedInput.empty()) {
        inBlockMode = false;
        programCode.clear();
        for (const auto& line : interactiveBlockLines) {
            programCode.push_back(line);
        }
        interactiveBlockLines.clear();
        lexAnalysis.clearTokens();
        lexAnalysis.generateTokens(programCode);
        executeScriptMode();
    } else {
        if (!input.empty() && input[0] != ' ' && input[0] != '\t') {
            cout << "Syntax Error: Expected indented block. Exiting block mode." << endl;
            interactiveBlockLines.clear();
            inBlockMode = false;
            return;
        }
        interactiveBlockLines.push_back(input);
    }
}

void Interface::executeScriptMode() {
    const auto& allTokens = lexAnalysis.getTokenInfo();
    for (size_t i = 0; i < allTokens.size(); ++i) {
        const auto& tokens = allTokens[i];
        pysubi.interpretLine(tokens);
    }
}
