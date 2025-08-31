#pragma once

class ASTNode
{
public:
	virtual ~ASTNode() {}
	virtual std::string toCpp const = 0
};

