#include "AST.h"

ASTNode::~ASTNode() {};

NumberNode::NumberNode(double v) : value(v) {};

double NumberNode::evaluate(double x) const {
     return value;
}

OperatorNode::OperatorNode(char o, ASTNode* l, ASTNode* r) : op(o), left(l), right(r) {}
double OperatorNode::evaluate(double x) const {
        if (!left || !right) throw std::runtime_error("Null child in OperatorNode");
        double l = left->evaluate(x);
        double r = right->evaluate(x);
        switch (op) {
        case '+': return l + r;
        case '-': return l - r;
        case '*': return l * r;
        case '/':
            if (r == 0) {
                std::cout << "Division by 0 is illegal";
                break;
            }
            else {
                return l / r;
            }
        case '^': return std::pow(l, r);
        }
        return 0; // should never happen
}

double matchFunc(std::string func, double v) {
    if (func == "sin") return std::sin(v);
    if (func == "cos") return std::cos(v);
    if (func == "tan") return std::tan(v);
    if (func == "arcsin" || func == "asin") return std::asin(v);
    if (func == "arccos" || func == "acos") return std::acos(v);
    if (func == "arctan" || func == "atan") return std::atan(v);
    if (func == "sqrt") return std::sqrt(v);
    if (func == "ln")  return std::log(v);

    if (func == "abs") return v > 0 ? v : -v;

    throw std::runtime_error("Unknown function: " + func);
}

double FunctionNode::evaluate(double x) const {
    double resolvedarg = arg->evaluate(x);
    return matchFunc(func, resolvedarg);
}