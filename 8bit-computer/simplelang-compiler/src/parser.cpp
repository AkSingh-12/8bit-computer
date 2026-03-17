#include "parser.h"
#include "ast.h"
#include <iostream>
#include <cstdlib>


Parser::Parser(Lexer& l) : lexer(l) {
    current = lexer.getNextToken();
}

void Parser::advance() {
    current = lexer.getNextToken();
}

bool Parser::match(TokenType type) {
    if (current.type == type) {
        advance();
        return true;
    }
    return false;
}

ProgramNode* Parser::parseProgram() {
    ProgramNode* program = new ProgramNode();

    while (current.type != TOKEN_EOF) {
        program->statements.push_back(parseStatement());
    }

    return program;
}

StatementNode* Parser::parseStatement() {

    if (current.type == TOKEN_INT)
        return parseVarDecl();

    if (current.type == TOKEN_IDENTIFIER)
        return parseAssignment();

    if (current.type == TOKEN_IF)
        return parseIf();

    std::cout << "Unexpected token\n";
    exit(1);
}

StatementNode* Parser::parseVarDecl() {

    match(TOKEN_INT);

    std::string name = current.value;
    match(TOKEN_IDENTIFIER);

    match(TOKEN_SEMICOLON);

    return new VarDeclNode(name);
}

StatementNode* Parser::parseAssignment() {

    std::string name = current.value;
    match(TOKEN_IDENTIFIER);

    match(TOKEN_ASSIGN);

    ExpressionNode* expr = parseExpression();

    match(TOKEN_SEMICOLON);

    return new AssignmentNode(name, expr);
}

StatementNode* Parser::parseIf() {

    match(TOKEN_IF);
    match(TOKEN_LPAREN);

    ExpressionNode* condition = parseExpression();

    match(TOKEN_RPAREN);
    match(TOKEN_LBRACE);

    IfNode* ifNode = new IfNode(condition);

    while (current.type != TOKEN_RBRACE) {
        ifNode->body.push_back(parseStatement());
    }

    match(TOKEN_RBRACE);

    return ifNode;
}

ExpressionNode* Parser::parseExpression() {

    ExpressionNode* left = parseTerm();

    while (current.type == TOKEN_PLUS || current.type == TOKEN_EQUAL) {

        std::string op = current.value;
        advance();

        ExpressionNode* right = parseTerm();

        left = new BinaryExprNode(op, left, right);
    }

    return left;
}

ExpressionNode* Parser::parseTerm() {

    if (current.type == TOKEN_NUMBER) {
        int value = std::stoi(current.value);
        advance();
        return new NumberNode(value);
    }

    if (current.type == TOKEN_IDENTIFIER) {
        std::string name = current.value;
        advance();
        return new IdentifierNode(name);
    }

    std::cout << "Invalid expression\n";
    exit(1);
}


