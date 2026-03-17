#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <iostream>

 class ASTNode {
public:
    virtual ~ASTNode() {}

    virtual void print(int indent = 0) = 0;
};
  

class StatementNode : public ASTNode {
};

class ExpressionNode : public ASTNode {
};

class ProgramNode : public ASTNode {
public:
    std::vector<StatementNode*> statements;

    void print(int indent = 0) override {
        std::cout << "Program\n";
        for (auto stmt : statements) {
            stmt->print(indent + 2);
        }
    }
};

class VarDeclNode : public StatementNode {
public:
    std::string name;

    VarDeclNode(const std::string& n) : name(n) {}

    void print(int indent = 0) override {
        std::cout << std::string(indent, ' ')
                  << "VarDecl: " << name << "\n";
    }
};

class IdentifierNode : public ExpressionNode {
public:
    std::string name;

    IdentifierNode(const std::string& n) : name(n) {}

    void print(int indent = 0) override {
        std::cout << std::string(indent, ' ')
                  << "Identifier: " << name << "\n";
    };
};
class NumberNode : public ExpressionNode {
public:
    int value;

    NumberNode(int v) : value(v) {}

    void print(int indent = 0) override {
        std::cout << std::string(indent, ' ')
                  << "Number: " << value << "\n";
    }
};
class BinaryExprNode : public ExpressionNode {
public:
    std::string op;
    ExpressionNode* left;
    ExpressionNode* right;

    BinaryExprNode(const std::string& oper,
                   ExpressionNode* l,
                   ExpressionNode* r)
        : op(oper), left(l), right(r) {}

    void print(int indent = 0) override {
        std::cout << std::string(indent, ' ')
                  << "BinaryExpr: " << op << "\n";
        left->print(indent + 2);
        right->print(indent + 2);
    }
};

class AssignmentNode : public StatementNode {
public:
    std::string name;
    ExpressionNode* expr;

    AssignmentNode(const std::string& n,
                   ExpressionNode* e)
        : name(n), expr(e) {}

    void print(int indent = 0) override {
        std::cout << std::string(indent, ' ')
                  << "Assignment: " << name << "\n";
        expr->print(indent + 2);
    }
};

class IfNode : public StatementNode {
public:
class IdentifierNode : public ExpressionNode {
public:
    ExpressionNode* condition;
    std::vector<StatementNode*> body;

    IfNode(ExpressionNode* cond) : condition(cond) {}

    void print(int indent = 0) override {
        std::cout << std::string(indent, ' ')
                  << "If\n";
        condition->print(indent + 2);

        for (auto stmt : body) {
            stmt->print(indent + 2);
        }
    }
};


#endif
