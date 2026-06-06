#pragma once

#include "ast.h"

#include <unordered_map>
#include <string>

class Interpreter {
public:
    void interpret(const Program& program);

private:
    void execute(const Stmt& stmt);
    double evaluate(const Expr& expr);

    std::unordered_map<std::string, double> environment;
};
