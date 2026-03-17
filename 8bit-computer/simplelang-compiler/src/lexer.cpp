#include "lexer.h"
#include <cctype>
#include <fstream>
 

Lexer::Lexer(const std::string& src) : source(src), pos(0) {}

char Lexer::peek() {
    if (pos >= source.size()) return '\0';
    return source[pos];
}

char Lexer::get() {
    if (pos >= source.size()) return '\0';
    return source[pos++];
}

void Lexer::skipWhitespace() {
    while (isspace(peek()))
        get();
}

Token Lexer::getNextToken() {
    skipWhitespace();

    char current = peek();

    if (current == '\0')
        return {TOKEN_EOF, ""};

    if (isalpha(current)) {
        std::string identifier;
        while (isalnum(peek()))
            identifier += get();

        if (identifier == "int")
            return {TOKEN_INT, identifier};
        if (identifier == "if")
            return {TOKEN_IF, identifier};

        return {TOKEN_IDENTIFIER, identifier};
    }

    if (isdigit(current)) {
        std::string number;
        while (isdigit(peek()))
            number += get();

        return {TOKEN_NUMBER, number};
    }

    if (current == '=') {
        get();
        if (peek() == '=') {
            get();
            return {TOKEN_EQUAL, "=="};
        }
        return {TOKEN_ASSIGN, "="};
    }

    if (current == '+') {
        get();
        return {TOKEN_PLUS, "+"};
    }

    if (current == ';') {
        get();
        return {TOKEN_SEMICOLON, ";"};
    }

    if (current == '(') {
        get();
        return {TOKEN_LPAREN, "("};
    }

    if (current == ')') {
        get();
        return {TOKEN_RPAREN, ")"};
    }

    if (current == '{') {
        get();
        return {TOKEN_LBRACE, "{"};
    }

    if (current == '}') {
        get();
        return {TOKEN_RBRACE, "}"};
    }

    get();
    return {TOKEN_EOF, ""};
}

