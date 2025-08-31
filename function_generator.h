#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <stack>
enum TokenType{ NUMBER, VARIABLE, OPERATOR, PAREN };

struct Token {
    std::string value;
    TokenType type;
};

class function_generator
{
    std::vector<Token> tokenise(const std::string& expr);
    std::vector<Token> inftopost(const std::vector<Token>& tokens);
};

