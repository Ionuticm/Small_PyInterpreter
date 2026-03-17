#ifndef AST_H
#define AST_H

#include <iostream>
#include <vector>

#include "../Token/Token.h"

enum class NodeType{
    Program,
    //Statements
    Function,If,Return,Assign,
    //Expressions
    Call,Infix, Prefix,
    //Literals
    Int,Boolean,Name,Null
};

struct Node{
    token::Token tok;
    NodeType type;

    virtual ~Node(){};
    virtual std::string TokenLiteral() = 0;
};

struct Statement : public Node{
    std::string TokenLiteral(){
        return tok.literal;
    }
};

struct Expression : public Node{
    std::string TokenLiteral(){
        return tok.literal;
    }
};

struct Program{
    std::vector<Statement*> statements;
    NodeType type;
    std::string TokenLiteral(){
        if ((statements.size()) !=0){
            return statements[0]->TokenLiteral();
        }
        else{
            return "";
        }
    }
    Program(){
        type = NodeType::Program;
        statements.reserve(20);
    }
    ~Program(){}
};

struct Identifier : public Expression{
    std::string name;
    Identifier(){ type = NodeType::Name; }
    Identifier(token::Token tok) {
        this->tok = tok;
        this->name = tok.literal;
        type = NodeType::Name;
    }
    std::string TokenLiteral(){
        return name;
    }
};

struct PrefixExpression : public Expression{
    std::string operator_;
    Expression* right;

    PrefixExpression(std::string op, Expression* r, token::Token t)
    : operator_(op), right(r) {
        tok = t;
        type = NodeType::Prefix;
    }

    std::string TokenLiteral(){
        return operator_+right->TokenLiteral();
    }
};

struct AssignStatement : public Statement{
    Identifier* name;
    Expression* value;

    AssignStatement(Identifier* n, Expression* v, token::Token t)
    : name(n), value(v) {
        tok = t;
        type = NodeType::Assign;
    }
    std::string TokenLiteral(){
        return name->TokenLiteral() + "=" + value->TokenLiteral() +"\n";
    }
};

struct ReturnStatement : public Statement{
    Expression* value;

    ReturnStatement(Expression* v, token::Token t)
    : value(v) {
        tok = t;
        type = NodeType::Return;
    }
    std::string TokenLiteral(){
        return "return " + value->TokenLiteral() + "\n";
    }
};

struct ElseStatement : public Statement{
    Program program;

    ElseStatement(Program p, token::Token t)
    : program(p) {
        tok = t;
        type = NodeType::If;
    }

    std::string TokenLiteral(){
        std::string tab = "     ";
        return "else:\n" + tab + program.TokenLiteral();
    }
};

struct IfStatement : public Statement{
    Program program;
    Expression* condition;
    ElseStatement* else_;

    IfStatement(Expression* c, Program p, ElseStatement* el, token::Token t)
    : condition(c), program(p), else_(el) {
        tok = t;
        type = NodeType::If;
    }

    IfStatement(Expression* c, Program p, token::Token t)
    : condition(c), program(p) {
        tok = t;
        type = NodeType::If;
        else_ = nullptr;
    }

    std::string TokenLiteral(){
        std::string out = "if " + condition->TokenLiteral() + ":\n" + program.TokenLiteral();
        if(else_) out += else_->TokenLiteral();
            return out;
    }
};

struct DefStatement : public Statement{
    std::vector<Identifier*> paras;
    Program program;
    std::string name;

    DefStatement(std::string n, std::vector<Identifier*> p, Program& pg, token::Token t)
    : paras(p), program(pg), name(n) {
        tok = t;
        type = NodeType::Function;
    }
    std::string TokenLiteral(){
        std::string progs = "";
        for (Statement* st : program.statements){
            progs+= st->TokenLiteral() + "\n";
        }
        std::string prs = "(";
        for(Identifier* p: paras){
            prs += p->TokenLiteral() + ",";
        }
        prs+=")";
        return "def" + name + prs + ":\n" + progs + "\n";
    }
};

struct Integer : public Expression{
    int value;
    Integer(token::Token tok, int value){
        this->tok = tok;
        this->value = value;
        type = NodeType::Int;
    }
    std::string TokenLiteral(){
        return tok.literal;
    }
};

struct InfixExpression : public Expression{
    Expression* leftValue;
    Expression* rightValue;
    std::string operator_;

    InfixExpression(){
        type = NodeType::Infix;
    }

    std::string TokenLiteral(){
        return "(" + leftValue->TokenLiteral() + " " + operator_ + " " + rightValue->TokenLiteral() + ")";
    }
};

struct CallExpression : public Expression{
    Expression* name;
    std::vector<Expression*> arguments;

    CallExpression(Expression* n, std::vector<Expression*> arg, token::Token t)
    : name(n), arguments(arg) {
        tok = t;
        type = NodeType::Call;
    }

    CallExpression(Expression* n, token::Token t)
    : name(n) {
        tok = t;
        type = NodeType::Call;
    }
    std::string TokenLiteral(){
        std::string args = "(";
        for(Expression* exp : arguments){
            args+= exp->TokenLiteral() + ",";
        }
        args += ")";
        return name->TokenLiteral() + args;
    }
};

#endif