#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <string>
#include <cmath>
#include <iostream>

class ASTNode {
public:
    virtual ~ASTNode();
    virtual double evaluate(double x) const = 0;
};

struct function {
    ASTNode* func;
    std::string string_func;
    bool isbounded = false;
    GLfloat lb;
    bool lb_inclusive;
    GLfloat ub;
    bool ub_inclusive;
    std::string input_variable;
    std::string output_variable;
};

class NumberNode : public ASTNode {
    double value;
public:
    NumberNode(double v);
    double evaluate(double x) const override;
};

class VariableNode : public ASTNode {
    std::string name;
public:
    VariableNode() : name("x") {}
    VariableNode(const std::string& n) : name(n) {}
    double evaluate(double x) const override { return x; }
};

class OperatorNode : public ASTNode {
    char op;
    ASTNode* left;
    ASTNode* right;
public:
    OperatorNode(char o, ASTNode* l, ASTNode* r);
    ~OperatorNode() { delete left; delete right; }
    double evaluate(double x) const override;
};

class FunctionNode : public ASTNode {
    std::string func;
    ASTNode* arg;
public:
    FunctionNode(const std::string& f, ASTNode* a) : func(f), arg(a) {}
    ~FunctionNode() { delete arg; }
    double evaluate(double x) const override;
};