#include "parser.h"

#include <stdexcept>
#include <utility>

Parser::Parser(std::vector<Token> tokens) : tokens(std::move(tokens)) {}

Program Parser::parse() {
    Program statements;

    while (!isAtEnd()) {
        statements.push_back(statement());
    }

    return statements;
}

std::unique_ptr<Stmt> Parser::statement() {
    if (match(TokenType::Let)) {
        return letStatement();
    }

    if (check(TokenType::Identifier) && checkNext(TokenType::Equal)) {
        return assignmentStatement();
    }

    if (match(TokenType::Print)) {
        return printStatement();
    }

    if (match(TokenType::If)) {
        return ifStatement();
    }

    if (match(TokenType::While)) {
        return whileStatement();
    }

    if (match(TokenType::LeftBrace)) {
        return blockStatement();
    }

    throw std::runtime_error("Expected statement.");
}

std::unique_ptr<Stmt> Parser::letStatement() {
    Token name = consume(TokenType::Identifier, "Expected variable name after 'let'.");
    consume(TokenType::Equal, "Expected '=' after variable name.");

    return std::make_unique<LetStmt>(name.lexeme, expression());
}

std::unique_ptr<Stmt> Parser::assignmentStatement() {
    Token name = consume(TokenType::Identifier, "Expected variable name.");
    consume(TokenType::Equal, "Expected '=' after variable name.");

    return std::make_unique<AssignStmt>(name.lexeme, expression());
}

std::unique_ptr<Stmt> Parser::printStatement() {
    consume(TokenType::LeftParen, "Expected '(' after 'print'.");
    std::unique_ptr<Expr> value = expression();
    consume(TokenType::RightParen, "Expected ')' after print expression.");

    return std::make_unique<PrintStmt>(std::move(value));
}

std::unique_ptr<Stmt> Parser::ifStatement() {
    consume(TokenType::LeftParen, "Expected '(' after 'if'.");
    std::unique_ptr<Expr> condition = expression();
    consume(TokenType::RightParen, "Expected ')' after if condition.");

    std::unique_ptr<Stmt> thenBranch = statement();
    std::unique_ptr<Stmt> elseBranch;

    if (match(TokenType::Else)) {
        elseBranch = statement();
    }

    return std::make_unique<IfStmt>(std::move(condition),
                                    std::move(thenBranch),
                                    std::move(elseBranch));
}

std::unique_ptr<Stmt> Parser::whileStatement() {
    consume(TokenType::LeftParen, "Expected '(' after 'while'.");
    std::unique_ptr<Expr> condition = expression();
    consume(TokenType::RightParen, "Expected ')' after while condition.");

    return std::make_unique<WhileStmt>(std::move(condition), statement());
}

std::unique_ptr<Stmt> Parser::blockStatement() {
    Program statements;

    while (!check(TokenType::RightBrace) && !isAtEnd()) {
        statements.push_back(statement());
    }

    consume(TokenType::RightBrace, "Expected '}' after block.");
    return std::make_unique<BlockStmt>(std::move(statements));
}

std::unique_ptr<Expr> Parser::expression() {
    return equality();
}

std::unique_ptr<Expr> Parser::equality() {
    std::unique_ptr<Expr> expr = comparison();

    while (match(TokenType::EqualEqual) || match(TokenType::BangEqual)) {
        Token op = previous();
        std::unique_ptr<Expr> right = comparison();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::comparison() {
    std::unique_ptr<Expr> expr = term();

    while (match(TokenType::Greater) || match(TokenType::GreaterEqual) ||
           match(TokenType::Less) || match(TokenType::LessEqual)) {
        Token op = previous();
        std::unique_ptr<Expr> right = term();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::term() {
    std::unique_ptr<Expr> expr = factor();

    while (match(TokenType::Plus) || match(TokenType::Minus)) {
        Token op = previous();
        std::unique_ptr<Expr> right = factor();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::factor() {
    std::unique_ptr<Expr> expr = primary();

    while (match(TokenType::Star) || match(TokenType::Slash)) {
        Token op = previous();
        std::unique_ptr<Expr> right = primary();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::primary() {
    if (match(TokenType::Number)) {
        return std::make_unique<NumberExpr>(previous().lexeme);
    }

    if (match(TokenType::Identifier)) {
        return std::make_unique<VariableExpr>(previous().lexeme);
    }

    if (match(TokenType::LeftParen)) {
        std::unique_ptr<Expr> expr = expression();
        consume(TokenType::RightParen, "Expected ')' after expression.");
        return expr;
    }

    throw std::runtime_error("Expected expression.");
}

bool Parser::match(TokenType type) {
    if (!check(type)) {
        return false;
    }

    advance();
    return true;
}

Token Parser::consume(TokenType type, const char* message) {
    if (check(type)) {
        return advance();
    }

    throw std::runtime_error(message);
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) {
        return false;
    }

    return peek().type == type;
}

bool Parser::checkNext(TokenType type) const {
    if (current + 1 >= static_cast<int>(tokens.size())) {
        return false;
    }

    return tokens[current + 1].type == type;
}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::EndOfFile;
}

const Token& Parser::advance() {
    if (!isAtEnd()) {
        current++;
    }

    return previous();
}

const Token& Parser::peek() const {
    return tokens[current];
}

const Token& Parser::previous() const {
    return tokens[current - 1];
}
