#include "lexer.h"

#include <stdexcept>
#include <utility>

Lexer::Lexer(std::string source) : source(std::move(source)) {}

std::vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }

    tokens.push_back({TokenType::EndOfFile, "", line});
    return tokens;
}

bool Lexer::isAtEnd() const {
    return current >= static_cast<int>(source.length());
}

char Lexer::advance() {
    return source[current++];
}

bool Lexer::match(char expected) {
    if (isAtEnd() || source[current] != expected) {
        return false;
    }

    current++;
    return true;
}

char Lexer::peek() const {
    if (isAtEnd()) {
        return '\0';
    }

    return source[current];
}

char Lexer::peekNext() const {
    if (current + 1 >= static_cast<int>(source.length())) {
        return '\0';
    }

    return source[current + 1];
}

void Lexer::scanToken() {
    char c = advance();

    switch (c) {
        case '(':
            addToken(TokenType::LeftParen);
            break;
        case ')':
            addToken(TokenType::RightParen);
            break;
        case '{':
            addToken(TokenType::LeftBrace);
            break;
        case '}':
            addToken(TokenType::RightBrace);
            break;
        case '=':
            addToken(match('=') ? TokenType::EqualEqual : TokenType::Equal);
            break;
        case '!':
            if (match('=')) {
                addToken(TokenType::BangEqual);
            } else {
                throw std::runtime_error("Unexpected character '!' on line " + std::to_string(line));
            }
            break;
        case '>':
            addToken(match('=') ? TokenType::GreaterEqual : TokenType::Greater);
            break;
        case '<':
            addToken(match('=') ? TokenType::LessEqual : TokenType::Less);
            break;
        case '+':
            addToken(TokenType::Plus);
            break;
        case '-':
            addToken(TokenType::Minus);
            break;
        case '*':
            addToken(TokenType::Star);
            break;
        case '/':
            if (match('/')) {
                while (peek() != '\n' && !isAtEnd()) {
                    advance();
                }
            } else {
                addToken(TokenType::Slash);
            }
            break;
        case ' ':
        case '\r':
        case '\t':
            break;
        case '\n':
            line++;
            break;
        default:
            if (isDigit(c)) {
                number();
            } else if (isAlpha(c)) {
                identifier();
            } else {
                throw std::runtime_error("Unexpected character '" + std::string(1, c) +
                                         "' on line " + std::to_string(line));
            }
            break;
    }
}

void Lexer::number() {
    while (isDigit(peek())) {
        advance();
    }

    if (peek() == '.' && isDigit(peekNext())) {
        advance();
        while (isDigit(peek())) {
            advance();
        }
    }

    addToken(TokenType::Number);
}

void Lexer::identifier() {
    while (isAlphaNumeric(peek())) {
        advance();
    }

    std::string text = source.substr(start, current - start);

    if (text == "let") {
        addToken(TokenType::Let);
    } else if (text == "print") {
        addToken(TokenType::Print);
    } else if (text == "if") {
        addToken(TokenType::If);
    } else if (text == "else") {
        addToken(TokenType::Else);
    } else if (text == "while") {
        addToken(TokenType::While);
    } else {
        addToken(TokenType::Identifier);
    }
}

void Lexer::addToken(TokenType type) {
    std::string lexeme = source.substr(start, current - start);
    tokens.push_back({type, lexeme, line});
}

bool Lexer::isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool Lexer::isAlpha(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           c == '_';
}

bool Lexer::isAlphaNumeric(char c) {
    return isAlpha(c) || isDigit(c);
}
