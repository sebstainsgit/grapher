#pragma once
#include "AST.h"

#include <iostream>
#include <stack>
#include <queue>
#include <sstream>
#include <cctype>
#include <cmath>
#include <vector>
#include <string>
#include <unordered_map>

class graph;
struct function;

enum TokenType { NUMBER, VARIABLE, OPERATOR, PAREN, FUNCTION, CONSTANT };

struct Token {
	std::string value;
	TokenType type;
	Token(const std::string& val, TokenType t) : value(val), type(t) {};
};

struct tokens_bounded {
	std::vector<Token> tokens;
	function fn;
};

class func_parser
{
	tokens_bounded tokenise(const std::string& expr);
	std::vector<Token> inftopost(const std::vector<Token>&tokens);
	ASTNode* buildAST(const std::vector<Token>& rpntokens);
public:
	const graph* parentgraph;
	function getfunc(const std::string& expr);
	func_parser(const graph* parent_graph) : parentgraph(parent_graph) {};
};