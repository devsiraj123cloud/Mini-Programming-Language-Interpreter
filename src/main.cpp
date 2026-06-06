#include "interpreter.h"
#include "lexer.h"
#include "parser.h"

#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

std::string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::Let:
            return "Let";
        case TokenType::Identifier:
            return "Identifier";
        case TokenType::Number:
            return "Number";
        case TokenType::Equal:
            return "Equal";
        case TokenType::EqualEqual:
            return "EqualEqual";
        case TokenType::BangEqual:
            return "BangEqual";
        case TokenType::Greater:
            return "Greater";
        case TokenType::GreaterEqual:
            return "GreaterEqual";
        case TokenType::Less:
            return "Less";
        case TokenType::LessEqual:
            return "LessEqual";
        case TokenType::Plus:
            return "Plus";
        case TokenType::Minus:
            return "Minus";
        case TokenType::Star:
            return "Star";
        case TokenType::Slash:
            return "Slash";
        case TokenType::Print:
            return "Print";
        case TokenType::If:
            return "If";
        case TokenType::Else:
            return "Else";
        case TokenType::While:
            return "While";
        case TokenType::LeftParen:
            return "LeftParen";
        case TokenType::RightParen:
            return "RightParen";
        case TokenType::LeftBrace:
            return "LeftBrace";
        case TokenType::RightBrace:
            return "RightBrace";
        case TokenType::EndOfFile:
            return "EndOfFile";
    }

    return "Unknown";
}

void printExpr(const Expr& expr) {
    if (const auto* number = dynamic_cast<const NumberExpr*>(&expr)) {
        std::cout << number->value;
    } else if (const auto* variable = dynamic_cast<const VariableExpr*>(&expr)) {
        std::cout << variable->name;
    } else if (const auto* binary = dynamic_cast<const BinaryExpr*>(&expr)) {
        std::cout << "(";
        printExpr(*binary->left);
        std::cout << " " << binary->op.lexeme << " ";
        printExpr(*binary->right);
        std::cout << ")";
    }
}

void printProgram(const Program& program) {
    for (const std::unique_ptr<Stmt>& stmt : program) {
        if (const auto* let = dynamic_cast<const LetStmt*>(stmt.get())) {
            std::cout << "LetStmt name=" << let->name << " value=";
            printExpr(*let->value);
            std::cout << '\n';
        } else if (const auto* assign = dynamic_cast<const AssignStmt*>(stmt.get())) {
            std::cout << "AssignStmt name=" << assign->name << " value=";
            printExpr(*assign->value);
            std::cout << '\n';
        } else if (const auto* print = dynamic_cast<const PrintStmt*>(stmt.get())) {
            std::cout << "PrintStmt expression=";
            printExpr(*print->expression);
            std::cout << '\n';
        } else if (const auto* block = dynamic_cast<const BlockStmt*>(stmt.get())) {
            std::cout << "BlockStmt\n";
            printProgram(block->statements);
        } else if (const auto* ifStmt = dynamic_cast<const IfStmt*>(stmt.get())) {
            std::cout << "IfStmt condition=";
            printExpr(*ifStmt->condition);
            std::cout << '\n';
        } else if (const auto* whileStmt = dynamic_cast<const WhileStmt*>(stmt.get())) {
            std::cout << "WhileStmt condition=";
            printExpr(*whileStmt->condition);
            std::cout << '\n';
        }
    }
}

void runSource(const std::string& source, bool debug) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();

    if (debug) {
        std::cout << "Tokens:\n";
        for (const Token& token : tokens) {
            std::cout << tokenTypeName(token.type)
                      << " \"" << token.lexeme << "\""
                      << " line " << token.line << '\n';
        }
    }

    Parser parser(tokens);
    Program program = parser.parse();

    if (debug) {
        std::cout << "\nAST:\n";
        printProgram(program);

        std::cout << "\nOutput:\n";
    }

    Interpreter interpreter;
    interpreter.interpret(program);
}

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Could not open source file: " + path);
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 2) {
            std::cerr << "Usage: " << argv[0] << " [source-file]\n";
            return 64;
        }

        if (argc == 2) {
            runSource(readFile(argv[1]), false);
        } else {
            std::string source = "let x = 123\nlet y = x * 10 + 5\nprint(y)";
            runSource(source, true);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
