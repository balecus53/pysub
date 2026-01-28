//
//  lexanalyzer.h
//  pySubInterpreter
//
//  Created by Caleb Su on 9/10/25.
//

#ifndef LEXANALYZER_H
#define LEXANALYZER_H

#include <vector>
#include <string>
#include <utility>

// Do not use using namespace std in headers to avoid namespace pollution.

enum class categoryType {
    KEYWORD,
    IDENTIFIER,
    STRING_LITERAL,
    NUMERIC_LITERAL,
    ASSIGNMENT_OP,
    ARITH_OP,
    LOGICAL_OP,
    RELATIONAL_OP,
    LEFT_PAREN,
    RIGHT_PAREN,
    COLON,
    COMMA,
    COMMENT,
    INDENT,
    UNKNOWN
};

// Canonical token type definitions
using tokenType = std::pair<std::string, categoryType>;
using tokenLineType = std::vector<tokenType>;
using AllTokensType = std::vector<tokenLineType>;

class LexicalAnalyzer {
public:
    void generateTokens(const std::vector<std::string>& programCode);
    void displayTokens();
    void clearTokens();
    tokenLineType getTokensForSingleLIne;
    const AllTokensType& getTokenInfo() const {return tokenInfo;}

private:
    AllTokensType tokenInfo;
    std::string getCategoryString(categoryType category);
    categoryType identifyCategory(const std::string& token);
};

#endif // LEXANALYZER_H
