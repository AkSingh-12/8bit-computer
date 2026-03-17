#ifndef LEXER_H
#define LEXER_H

#include <string>

enum TokenType {
    TOKEN_INT,
    TOKEN_IF,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_ASSIGN,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_EQUAL,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_SEMICOLON,
    TOKEN_EOF
};

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
private:
    std::string source;
    int pos;

    char peek();
    char get();
    void skipWhitespace();

public:
    Lexer(const std::string& src);
    Token getNextToken();
};

#endif

