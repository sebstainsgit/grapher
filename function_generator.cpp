#include "function_generator.h"

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool rightAssociative(char op) {
    return op == '^';
}

std::vector<Token> function_generator::tokenise(const std::string& expr) {
    std::vector<Token> tokens;
    for (int i = 0; i < expr.size(); ) {
        if (isspace(expr[i])) {
            i++;
            continue;
        } else if (isdigit(expr[i]) || expr[i] == '.') { //case number
            std::string num;
            //if number, keep going until end of number
            while (i < expr.size() && (isdigit(expr[i]) || expr[i] == '.'))
            num += expr[i++];
            tokens.push_back({ num, NUMBER });
        } else if (expr[i] == 'x') {                    //case variable
            tokens.push_back({ "x", VARIABLE });
            i++;
        } else if (expr[i] == '(' || expr[i] == ')') {  //case bracket
            tokens.push_back({ std::string(1, expr[i]), PAREN });
            i++;
        }
        else {
            std::cout << "Unknown character" << expr[i] << ""; // error
            break;
        }
    }
    return tokens;
}
// just the shunting yard
std::vector<Token> function_generator::inftopost(const std::vector<Token>& tokens) {
    std::vector<Token> output;
    std::stack<Token> ops;

    for (auto& t : tokens) {
        if (t.type == NUMBER || t.type == VARIABLE) {
            output.push_back(t);
        } else if (t.type == OPERATOR) {
            while (!ops.empty() && ops.top().type == OPERATOR) {
                char o1 = t.value[0];
                char o2 = ops.top().value[0];
                //if left and
                if ((!rightAssociative(o1) && precedence(o1)) <= precedence(o2)
                    || (rightAssociative(o1) && precedence(o1)) < precedence(o2)) {

                }
            }
        }
    }
}
