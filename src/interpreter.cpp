#include "interpreter.h"

#include <iostream>
#include <stdexcept>
#include <utility>

void Interpreter::interpret(const Program& program) {
    for (const std::unique_ptr<Stmt>& stmt : program) {
        execute(*stmt);
    }
}

void Interpreter::execute(const Stmt& stmt) {
    if (const auto* letStmt = dynamic_cast<const LetStmt*>(&stmt)) {
        double value = evaluate(*letStmt->value);
        environment[letStmt->name] = value;
        return;
    }

    if (const auto* assignStmt = dynamic_cast<const AssignStmt*>(&stmt)) {
        if (environment.find(assignStmt->name) == environment.end()) {
            throw std::runtime_error("Undefined variable: " + assignStmt->name);
        }

        environment[assignStmt->name] = evaluate(*assignStmt->value);
        return;
    }

    if (const auto* printStmt = dynamic_cast<const PrintStmt*>(&stmt)) {
        double value = evaluate(*printStmt->expression);
        std::cout << value << '\n';
        return;
    }

    if (const auto* blockStmt = dynamic_cast<const BlockStmt*>(&stmt)) {
        for (const std::unique_ptr<Stmt>& blockStatement : blockStmt->statements) {
            execute(*blockStatement);
        }
        return;
    }

    if (const auto* ifStmt = dynamic_cast<const IfStmt*>(&stmt)) {
        if (evaluate(*ifStmt->condition) != 0) {
            execute(*ifStmt->thenBranch);
        } else if (ifStmt->elseBranch) {
            execute(*ifStmt->elseBranch);
        }
        return;
    }

    if (const auto* whileStmt = dynamic_cast<const WhileStmt*>(&stmt)) {
        while (evaluate(*whileStmt->condition) != 0) {
            execute(*whileStmt->body);
        }
        return;
    }

    throw std::runtime_error("Unknown statement type.");
}

double Interpreter::evaluate(const Expr& expr) {
    if (const auto* number = dynamic_cast<const NumberExpr*>(&expr)) {
        return std::stod(number->value);
    }

    if (const auto* variable = dynamic_cast<const VariableExpr*>(&expr)) {
        auto it = environment.find(variable->name);
        if (it == environment.end()) {
            throw std::runtime_error("Undefined variable: " + variable->name);
        }
        return it->second;
    }

    if (const auto* binary = dynamic_cast<const BinaryExpr*>(&expr)) {
        double left = evaluate(*binary->left);
        double right = evaluate(*binary->right);

        switch (binary->op.type) {
            case TokenType::Plus:
                return left + right;
            case TokenType::Minus:
                return left - right;
            case TokenType::Star:
                return left * right;
            case TokenType::Slash:
                if (right == 0) {
                    throw std::runtime_error("Division by zero.");
                }
                return left / right;
            case TokenType::EqualEqual:
                return left == right ? 1 : 0;
            case TokenType::BangEqual:
                return left != right ? 1 : 0;
            case TokenType::Greater:
                return left > right ? 1 : 0;
            case TokenType::GreaterEqual:
                return left >= right ? 1 : 0;
            case TokenType::Less:
                return left < right ? 1 : 0;
            case TokenType::LessEqual:
                return left <= right ? 1 : 0;
            default:
                break;
        }
    }

    throw std::runtime_error("Unknown expression type.");
}
