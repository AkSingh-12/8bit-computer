#include "codegen.h"

#include <sstream>
#include <stdexcept>
#include <algorithm>

CodeGenerator::CodeGenerator() : tempCounter(0), labelCounter(0) {}

std::string CodeGenerator::newTemp() {
    std::ostringstream out;
    out << "__tmp" << tempCounter++;
    std::string name = out.str();
    dataSymbols.push_back(name);
    return name;
}

std::string CodeGenerator::newLabel(const std::string& prefix) {
    std::ostringstream out;
    out << prefix << "_" << labelCounter++;
    return out.str();
}

void CodeGenerator::collectDeclaredVars(const ProgramNode* program) {
    for (const StatementNode* stmt : program->statements) {
        const VarDeclNode* var = dynamic_cast<const VarDeclNode*>(stmt);
        if (var == nullptr) {
            continue;
        }

        if (std::find(dataSymbols.begin(), dataSymbols.end(), var->name) == dataSymbols.end()) {
            dataSymbols.push_back(var->name);
        }
    }
}

std::string CodeGenerator::emitExprToA(const ExpressionNode* expr) {
    if (const NumberNode* num = dynamic_cast<const NumberNode*>(expr)) {
        std::ostringstream out;
        out << "\tldi A " << num->value << "\n";
        return out.str();
    }

    if (const IdentifierNode* id = dynamic_cast<const IdentifierNode*>(expr)) {
        std::ostringstream out;
        out << "\tlda %" << id->name << "\n";
        return out.str();
    }

    if (const BinaryExprNode* bin = dynamic_cast<const BinaryExprNode*>(expr)) {
        if (bin->op == "+") {
            std::string leftTemp = newTemp();
            std::ostringstream out;
            out << emitExprToA(bin->left);
            out << "\tsta %" << leftTemp << "\n";
            out << emitExprToA(bin->right);
            out << "\tmov B A\n";
            out << "\tlda %" << leftTemp << "\n";
            out << "\tadd\n";
            return out.str();
        }

        throw std::runtime_error("Unsupported binary operator in expression: " + bin->op);
    }

    throw std::runtime_error("Unsupported expression node");
}

std::string CodeGenerator::emitConditionJumpFalse(const ExpressionNode* condition, const std::string& falseLabel) {
    if (const BinaryExprNode* bin = dynamic_cast<const BinaryExprNode*>(condition)) {
        if (bin->op == "==") {
            std::string leftTemp = newTemp();
            std::ostringstream out;
            out << emitExprToA(bin->left);
            out << "\tsta %" << leftTemp << "\n";
            out << emitExprToA(bin->right);
            out << "\tmov B A\n";
            out << "\tlda %" << leftTemp << "\n";
            out << "\tcmp\n";
            out << "\tjne %" << falseLabel << "\n";
            return out.str();
        }
    }

    // Fallback: treat condition as truthy if non-zero.
    std::ostringstream out;
    out << emitExprToA(condition);
    out << "\tldi B 0\n";
    out << "\tcmp\n";
    out << "\tje %" << falseLabel << "\n";
    return out.str();
}

std::string CodeGenerator::emitIf(const IfNode* ifNode) {
    std::string endLabel = newLabel("if_end");
    std::ostringstream out;

    out << emitConditionJumpFalse(ifNode->condition, endLabel);
    out << emitBlock(ifNode->body);
    out << endLabel << ":\n";

    return out.str();
}

std::string CodeGenerator::emitStatement(const StatementNode* stmt) {
    if (dynamic_cast<const VarDeclNode*>(stmt) != nullptr) {
        return "";
    }

    if (const AssignmentNode* assign = dynamic_cast<const AssignmentNode*>(stmt)) {
        std::ostringstream out;
        out << emitExprToA(assign->expr);
        out << "\tsta %" << assign->name << "\n";
        return out.str();
    }

    if (const IfNode* ifNode = dynamic_cast<const IfNode*>(stmt)) {
        return emitIf(ifNode);
    }

    throw std::runtime_error("Unsupported statement node");
}

std::string CodeGenerator::emitBlock(const std::vector<StatementNode*>& statements) {
    std::ostringstream out;
    for (const StatementNode* stmt : statements) {
        out << emitStatement(stmt);
    }
    return out.str();
}

std::string CodeGenerator::generate(const ProgramNode* program) {
    dataSymbols.clear();
    tempCounter = 0;
    labelCounter = 0;

    collectDeclaredVars(program);

    std::ostringstream out;
    out << ".text\n\n";
    out << emitBlock(program->statements);
    out << "\thlt\n\n";
    out << ".data\n\n";

    for (const std::string& symbol : dataSymbols) {
        out << symbol << " = 0\n";
    }

    return out.str();
}
