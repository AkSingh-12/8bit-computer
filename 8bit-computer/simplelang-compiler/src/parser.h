#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"

class Parser {
private:
    Lexer& lexer;
    Token current;

    void advance();
    bool match(TokenType type);

    StatementNode* parseStatement();
    StatementNode* parseVarDecl();
    StatementNode* parseAssignment();
    StatementNode* parseIf();
    ExpressionNode* parseExpression();
    ExpressionNode* parseTerm();

public:
    Parser(Lexer& l);
    ProgramNode* parseProgram();
};

#endif
