#pragma once

#include "ast.h"
#include "token.h"

#include <memory>
#include <vector>

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    Program parse();

private:
    std::unique_ptr<Stmt> statement();
    std::unique_ptr<Stmt> letStatement();
    std::unique_ptr<Stmt> assignmentStatement();
    std::unique_ptr<Stmt> printStatement();
    std::unique_ptr<Stmt> ifStatement();
    std::unique_ptr<Stmt> whileStatement();
    std::unique_ptr<Stmt> blockStatement();

    std::unique_ptr<Expr> expression();
    std::unique_ptr<Expr> equality();
    std::unique_ptr<Expr> comparison();
    std::unique_ptr<Expr> term();
    std::unique_ptr<Expr> factor();
    std::unique_ptr<Expr> primary();

    bool match(TokenType type);
    Token consume(TokenType type, const char* message);
    bool check(TokenType type) const;
    bool checkNext(TokenType type) const;
    bool isAtEnd() const;
    const Token& advance();
    const Token& peek() const;
    const Token& previous() const;

    std::vector<Token> tokens;
    int current = 0;
};
