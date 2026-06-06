#pragma once

#include <string>

enum class TokenType {
    Let,
    Identifier,
    Number,
    Equal,
    EqualEqual,
    BangEqual,
    Greater,
    GreaterEqual,
    Less,
    LessEqual,
    Plus,
    Minus,
    Star,
    Slash,
    Print,
    If,
    Else,
    While,
    LeftParen,
    RightParen,
    LeftBrace,
    RightBrace,
    EndOfFile
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
};
