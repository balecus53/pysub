#include "lexanalyzer.h"
#include <iostream>
#include <cctype> // for isdigit, isalpha, isspace

using namespace std;

// Helper function to get a string representation of the categoryType
string LexicalAnalyzer::getCategoryString(categoryType category) {
    if (category == categoryType::KEYWORD) return "KEYWORD";
    else if (category == categoryType::IDENTIFIER) return "IDENTIFIER";
    else if (category == categoryType::STRING_LITERAL) return "STRING_LITERAL";
    else if (category == categoryType::NUMERIC_LITERAL) return "NUMERIC_LITERAL";
    else if (category == categoryType::ASSIGNMENT_OP) return "ASSIGNMENT_OP";
    else if (category == categoryType::ARITH_OP) return "ARITH_OP";
    else if (category == categoryType::LOGICAL_OP) return "LOGICAL_OP";
    else if (category == categoryType::RELATIONAL_OP) return "RELATIONAL_OP";
    else if (category == categoryType::LEFT_PAREN) return "LEFT_PAREN";
    else if (category == categoryType::RIGHT_PAREN) return "RIGHT_PAREN";
    else if (category == categoryType::COLON) return "COLON";
    else if (category == categoryType::COMMA) return "COMMA";
    else if (category == categoryType::COMMENT) return "COMMENT";
    else if (category == categoryType::INDENT) return "INDENT";
    else if (category == categoryType::UNKNOWN) return "UNKNOWN";
    else return "UNKNOWN";
}

// Generates token and category pairs for each line of code
void LexicalAnalyzer::generateTokens(const vector<string>& programCode) {
    // Clear any previous token information
    tokenInfo.clear();

    for (const string& line : programCode) {
        tokenLineType currentLineTokens;
        size_t i = 0;
        
        // Handle indentation at the beginning of the line
        if (!line.empty() && isspace(line[0])) {
            size_t indentCount = 0;
            while (i < line.length() && isspace(line[i])) {
                indentCount++;
                i++;
            }
            if (indentCount > 0) {
                currentLineTokens.push_back({string(indentCount, ' '), categoryType::INDENT});
            }
        }

        while (i < line.length()) {
            char c = line[i];

            if (isdigit(c)) {
                string literal = "";
                while (i < line.length() && isdigit(line[i])) {
                    literal += line[i];
                    i++;
                }
                currentLineTokens.push_back({literal, categoryType::NUMERIC_LITERAL});
            } else if (isalpha(c)) {
                string identifier = "";
                while (i < line.length() && isalnum(line[i])) {
                    identifier += line[i];
                    i++;
                }
                // Check for keywords and logical operators
                if (identifier == "if" || identifier == "else" || identifier == "print" || identifier == "return") {
                    currentLineTokens.push_back({identifier, categoryType::KEYWORD});
                } else if (identifier == "and" || identifier == "or" || identifier == "not") {
                     currentLineTokens.push_back({identifier, categoryType::LOGICAL_OP});
                } else {
                    currentLineTokens.push_back({identifier, categoryType::IDENTIFIER});
                }
            } else if (c == '\'' || c == '"') {
                char quoteChar = c;
                string literal = string(1, quoteChar);
                i++;
                while (i < line.length() && line[i] != quoteChar) {
                    literal += line[i];
                    i++;
                }
                if (i < line.length() && line[i] == quoteChar) {
                    literal += line[i];
                    i++;
                    currentLineTokens.push_back({literal, categoryType::STRING_LITERAL});
                } else {
                    currentLineTokens.push_back({literal, categoryType::UNKNOWN}); // Unmatched quote
                }
            } else if (c == '#') {
                string comment = line.substr(i);
                currentLineTokens.push_back({comment, categoryType::COMMENT});
                i = line.length(); // End of line
            } else if (isspace(c)) {
                i++; // Skip other whitespace
            } else if (c == '(') {
                currentLineTokens.push_back({"(", categoryType::LEFT_PAREN});
                i++;
            } else if (c == ')') {
                currentLineTokens.push_back({")", categoryType::RIGHT_PAREN});
                i++;
            } else if (c == ':') {
                currentLineTokens.push_back({":", categoryType::COLON});
                i++;
            } else if (c == ',') {
                currentLineTokens.push_back({",", categoryType::COMMA});
                i++;
            } else if (c == '+' || c == '-' || c == '*' || c == '/') {
                currentLineTokens.push_back({string(1, c), categoryType::ARITH_OP});
                i++;
            } else if (c == '=') {
                if (i + 1 < line.length() && line[i + 1] == '=') {
                    currentLineTokens.push_back({"==", categoryType::RELATIONAL_OP});
                    i += 2;
                } else {
                    currentLineTokens.push_back({"=", categoryType::ASSIGNMENT_OP});
                    i++;
                }
            } else if (c == '>' || c == '<' || c == '!') {
                if (i + 1 < line.length() && line[i + 1] == '=') {
                    currentLineTokens.push_back({line.substr(i, 2), categoryType::RELATIONAL_OP});
                    i += 2;
                } else {
                    if (c == '!') { // '!' by itself is unknown
                        currentLineTokens.push_back({string(1, c), categoryType::UNKNOWN});
                    } else {
                        currentLineTokens.push_back({string(1, c), categoryType::RELATIONAL_OP});
                    }
                    i++;
                }
            } else {
                currentLineTokens.push_back({string(1, c), categoryType::UNKNOWN});
                i++;
            }
        }
        tokenInfo.push_back(currentLineTokens);
    }
}

// Displays the Lexical Analysis data
void LexicalAnalyzer::displayTokens() {
    if (tokenInfo.empty()) {
        cout << "No token information to display." << endl;
        return;
    }
    for (size_t i = 0; i < tokenInfo.size(); ++i) {
        cout << "Line " << i + 1 << ": ";
        if (tokenInfo[i].empty()) {
            cout << "No tokens found." << endl;
            continue;
        }
        for (const auto& tokenPair : tokenInfo[i]) {
            cout << "(" << tokenPair.first << ", " << getCategoryString(tokenPair.second) << ") ";
        }
        cout << endl;
    }
}

void LexicalAnalyzer::clearTokens() {
    tokenInfo.clear();
}

tokenLineType LexicalAnalyzer::getTokensForSingleLine() {
    if (!tokenInfo.empty()) {
        return tokenInfo[0];
    }
    return {};
}
