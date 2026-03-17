#ifndef CODEGEN_H
#define CODEGEN_H

#include <string>
#include <vector>
#include "ast.h"

class CodeGenerator {
private:
    std::vector<std::string> dataSymbols;
    int tempCounter;
    int labelCounter;

    std::string newTemp();
    std::string newLabel(const std::string& prefix);
    void collectDeclaredVars(const ProgramNode* program);

    std::string emitStatement(const StatementNode* stmt);
    std::string emitBlock(const std::vector<StatementNode*>& statements);
    std::string emitExprToA(const ExpressionNode* expr);
    std::string emitIf(const IfNode* ifNode);
    std::string emitConditionJumpFalse(const ExpressionNode* condition, const std::string& falseLabel);

public:
    CodeGenerator();
    std::string generate(const ProgramNode* program);
};

#endif
