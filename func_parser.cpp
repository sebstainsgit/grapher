#include "func_parser.h"
#include "graph.h"

std::unordered_map<std::string, double> constants = {
    {"pi", 3.141592653},
    {"e", 2.7182818284},
    {"rad", 3.141592653 / 180},
};

bool cyclethroughconstants(std::string name) {
    for (auto i = constants.begin(); i != constants.end(); i++) {
        if (i->first == name) {
            return true;
        }
    }
    return false;
}
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool rightAssociative(char op) {
    return op == '^';
}

tokens_bounded func_parser::tokenise(const std::string& expr) {
    std::vector<Token> tokens;
    auto fn = function();
    //uses to preprocess
    int pos = 0;

    while (pos < expr.size() && isspace(expr[pos])) pos++;

    if (pos < expr.size() && (expr[pos] == 'x' || expr[pos] == 'y' || expr[pos] == 'z')) {
        fn.output_variable = std::string(1, expr[pos]);
        pos++;
        while (pos < expr.size() && (expr[pos] == '=' || isspace(expr[pos]))) pos++;
    }

    for (size_t i = pos; i < expr.size();) {
        if (isspace(expr[i])) {
            i++;
            continue;
        }

        if (isdigit(expr[i]) || expr[i] == '.') {
            std::string num;
            while (i < expr.size() && (isdigit(expr[i]) || expr[i] == '.')) {
                num += expr[i++];
            }
            tokens.push_back({ num, NUMBER });

            if (i < expr.size() && (expr[i] == '(' || isalpha(expr[i]) || std::string(1, expr[i]) == fn.input_variable)) {
                tokens.push_back({ "*", OPERATOR });
            }
        }

        else if (expr[i] == 'x' || expr[i] == 'y' || expr[i] == 'z') {
            if (!tokens.empty() &&
                (tokens.back().type == NUMBER || tokens.back().type == VARIABLE || tokens.back().value == ")")) {
                tokens.push_back({ "*", OPERATOR });
            }
            auto variable = std::string(1, expr[i]);

            tokens.push_back({variable, VARIABLE});
            if (fn.input_variable.empty()) {
                fn.input_variable = variable;
            }

            i++;
        }
        // Operators
        else if (strchr("+-*/^", expr[i])) {
            tokens.push_back({ std::string(1, expr[i]), OPERATOR });
            i++;
        }
        //constrains values for x expects { a < x < b }
        else if (expr[i] == '{') {
            i++;
            fn.isbounded = true;

            // --- Lower bound ---
            while (i < expr.size() && expr[i] == ' ') i++; //skip spaces

            std::string lwb;
            if (i < expr.size() && expr[i] == '-') lwb += expr[i++];
            while (i < expr.size() && (isdigit(expr[i]) || expr[i] == '.')) {
                lwb += expr[i++];
            }
            fn.lb = lwb.empty() ? -std::nan("") : std::atof(lwb.c_str());

            // --- Expect "<" or "<=" ---
            while (i < expr.size() && expr[i] == ' ') i++;
            if (i < expr.size() && expr[i] == '<') {
                if (i + 1 < expr.size() && expr[i + 1] == '=') {
                    fn.lb_inclusive = true;
                    i += 2; // skip "<="
                }
                else {
                    fn.lb_inclusive = false;
                    i++;    // skip "<"
                }
            }

            while (i < expr.size() && expr[i] == ' ') i++;
            if (i < expr.size() && expr[i] == 'x') i++;

            while (i < expr.size() && expr[i] == ' ') i++;
            if (i < expr.size() && expr[i] == '<') {
                if (i + 1 < expr.size() && expr[i + 1] == '=') {
                    fn.ub_inclusive = true;
                    i += 2;
                }
                else {
                    fn.ub_inclusive = false;
                    i++;
                }
            }

            while (i < expr.size() && expr[i] == ' ') i++;
            std::string upb;
            if (i < expr.size() && expr[i] == '-') upb += expr[i++];
            while (i < expr.size() && (isdigit(expr[i]) || expr[i] == '.')) {
                upb += expr[i++];
            }
            fn.ub = upb.empty() ? std::nan("") : std::atof(upb.c_str());

            while (i < expr.size() && expr[i] != '}') i++;
            if (i < expr.size() && expr[i] == '}') i++;

            std::cout << "Parsed: " << fn.lb << (fn.lb_inclusive ? " <= " : " < ") << "x" << (fn.ub_inclusive ? " <= " : " < ") << fn.ub << std::endl;

            continue;
        }


        // Parentheses
        else if (expr[i] == '(' || expr[i] == ')') {
            // implicit multiply: e.g., "2(" or "x("
            if (expr[i] == '(' && !tokens.empty() &&
                (tokens.back().type == NUMBER || tokens.back().type == VARIABLE || tokens.back().value == ")")) {
                tokens.push_back({ "*", OPERATOR });
            }
            tokens.push_back({ std::string(1, expr[i]), PAREN });
            i++;
        }
        // function names oridentifiers
        else if (isalpha(expr[i])) {
            std::string name;
            while (i < expr.size() && isalpha(expr[i])) {
                name += expr[i++];
            }

            if (name == fn.input_variable) {
                if (!tokens.empty() &&
                    (tokens.back().type == NUMBER || tokens.back().value == ")" || tokens.back().type == VARIABLE)) {
                    tokens.push_back({ "*", OPERATOR });
                }
                tokens.push_back({ fn.input_variable, VARIABLE });
            }
            else if (cyclethroughconstants(name)) {
                //insert implicit * if previous token was a number, variable, or ')'
                if (!tokens.empty() &&
                    (tokens.back().type == NUMBER || tokens.back().type == VARIABLE || tokens.back().value == ")")) {
                    tokens.push_back({ "*", OPERATOR });
                }
                tokens.push_back({ name, CONSTANT });
            }

            else {
                // Implicit multiply if function follows number, variable, or ")"
                if (!tokens.empty() &&
                    (tokens.back().type == NUMBER || tokens.back().type == VARIABLE || tokens.back().value == ")")) {
                    tokens.push_back({ "*", OPERATOR });
                }
                tokens.push_back({ name, FUNCTION });
            }
        }
        else {
            std::cout << "Unknown character: " << expr[i] << std::endl;
            break;
        }
    }

    return { tokens, fn};
}


// shunting yard
std::vector<Token> func_parser::inftopost(const std::vector<Token>& tokens) {
    std::vector<Token> output;
    std::stack<Token> ops;

    for (auto& t : tokens) {
        if (t.type == NUMBER || t.type == VARIABLE || t.type == CONSTANT) {
            output.push_back(t);
        }
        else if (t.type == OPERATOR) {
            while (!ops.empty() && ops.top().type == OPERATOR) {
                char o1 = t.value[0];
                char o2 = ops.top().value[0];
                if ((!rightAssociative(o1) && precedence(o1) <= precedence(o2)) || (rightAssociative(o1) && precedence(o1) < precedence(o2))) {
                    output.push_back(ops.top()); ops.pop();
                }
                else break;
            }
            ops.push(t);
        }
        else if (t.type == FUNCTION) {
            ops.push(t);
        }
        else if (t.value == "(") {
            ops.push(t);
        }
        else if (t.value == ")") {
            while (!ops.empty() && ops.top().value != "(") {
                output.push_back(ops.top()); ops.pop();
            }
            if (!ops.empty() && ops.top().value == "(") {
                ops.pop();
            }
            if (!ops.empty() && ops.top().type == FUNCTION) {
                output.push_back(ops.top()); ops.pop();
            }
        }
    }
    while (!ops.empty()) { output.push_back(ops.top()); ops.pop(); }
    return output;
}

ASTNode* func_parser::buildAST(const std::vector<Token>& rpn) {
    std::stack<ASTNode*> st;

    for (auto& t : rpn) {
        if (t.type == NUMBER) {
            st.push(new NumberNode(std::stod(t.value)));
        }
        else if (t.type == VARIABLE) {
            st.push(new VariableNode(t.value));
        }
        else if (t.type == OPERATOR) {
            // Pop right first, then left (stack is LIFO)
            ASTNode* right = st.top(); st.pop();
            ASTNode* left = st.top(); st.pop();
            st.push(new OperatorNode(t.value[0], left, right));
        } else if (t.type == FUNCTION) {
            ASTNode* arg = st.top(); st.pop();
            st.push(new FunctionNode(t.value, arg));
        }
        else if (t.type == CONSTANT) {
            st.push(new NumberNode(constants[t.value]));
        }
    }
    return st.top(); // root of AST
}

function func_parser::getfunc(const std::string &expression) {
    std::string expr = expression;
    //preprocesses and removes y cause i write it sometimes and its annoying
    /*expr.erase(0, expr.find_first_not_of(" \t"));
    if (expr.rfind("y=", 0) == 0) expr = expr.substr(2);
    else if (expr.rfind("y = ", 0) == 0) expr = expr.substr(4);*/

    auto tokens_and_fn = tokenise(expr);
    function finalfn = tokens_and_fn.fn;
    auto rpntokens = inftopost(tokens_and_fn.tokens);


    std::cout << finalfn.lb << " < x <  " << finalfn.ub << std::endl;

    if (!finalfn.isbounded) {
        finalfn.lb = -(GLfloat)parentgraph->xspan;
        finalfn.ub = (GLfloat)parentgraph->xspan;
    }

    if (finalfn.input_variable.empty()) finalfn.input_variable = "x";
    if (finalfn.output_variable.empty()) finalfn.output_variable = "y";

    finalfn.func = buildAST(rpntokens),
    finalfn.string_func = expr;

    return finalfn;
}