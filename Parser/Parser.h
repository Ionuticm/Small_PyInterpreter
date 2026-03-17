#ifndef PARSER_H
#define PARSER_H

#include <iostream>
#include <format>
#include <unordered_map>
#include <functional>

#include "../Token/Token.h"
#include "../Lexer/Lexer.h"
#include "../ast/ast.h"

using PrefixParseFn = std::function<Expression*()>;
using InfixParseFn = std::function<Expression*(Expression*)>;

enum precedence{
    LOWEST,
    EQUALS,
    COMPARE,
    SUM,
    PRODUCT,
    PREFIX,
    CALL
};

inline std::unordered_map<token::Type ,precedence> precedences={
    {token::EQ, EQUALS},
    {token::NOTEQ, EQUALS},
    {token::LT, COMPARE},
    {token::GT, COMPARE},
    {token::ADDITION, SUM},
    {token::MINUS, SUM},
    {token::MULTIPLY, PRODUCT},
    {token::DIVIDE, PRODUCT},
    {token::LPARAN, CALL}
};

struct Parser{
    Lexer* l;

    token::Token curTok;
    token::Token nextTok;

    std::unordered_map<token::Type, PrefixParseFn> PrefixParseFns;
    std::unordered_map<token::Type, InfixParseFn> InfixParseFns;

    std::vector<std::string> errors;

    Parser(Lexer* l){
        this->l = l;
        curTok = l->nextToken();
        nextTok = l->nextToken();
        errors.reserve(10);
        //prefix
        registerPrefix(token::IDENTIF, [this]() ->Expression*{
            return parseIdentifier();
        });
        registerPrefix(token::INT, [this]()->Expression*{
            return parseInteger();
        });
        registerPrefix(token::NOT, [this]()->Expression*{
            return parsePrefixExpression();
        });
        registerPrefix(token::MINUS, [this]()->Expression*{
            return parsePrefixExpression();
        });
        registerPrefix(token::LPARAN, [this]()->Expression*{
            return parseGroupExpression();
        });
        
        //infix
        registerInfix(token::ADDITION, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::MINUS, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::MULTIPLY, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::DIVIDE, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::EQ, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::NOTEQ, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::LT, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::GT, [this](Expression* left)->Expression*{
            return parseInfixExpression(left);
        });
        registerInfix(token::LPARAN,[this](Expression* left)->Expression*{
            return parseCallExpression(left);
        });
    }
    void nextToken(){
        curTok = nextTok;
        nextTok = l->nextToken();
    }
    precedence peekPrecedence(){
        return precedences[nextTok.type];
    }
    precedence curPrecedence(){
        return precedences[curTok.type];
    }

    bool curTokIs(token::Type t){
        return curTok.type == t;
    }
    bool nextTokIs(token::Type t){
        return nextTok.type == t;
    }

    bool expectPeek(token::Type t){
        if(nextTokIs(t)){
            nextToken();
            return true;
        }
        else{
            errors.push_back(peekError(t));
            return false;
        }
    }
    std::string peekError(token::Type t){
        return "expected " + t + " but got " + nextTok.type + " instead.";
    }
    bool checkProperIndent(){
        if(!expectPeek(token::COLON)){
            return false;
        }
        if(!expectPeek(token::NEWLINE)){
            return false;
        }
        if(!expectPeek(token::INDENT)){
            return false;
        }
        nextToken();
        return true;
    }
    //Statements
    Statement* parseAssignStatement(){
        Identifier* ident = new Identifier(curTok);
        nextToken();
        token::Token t = curTok;
        nextToken();
        Expression* val = parseExpression(LOWEST);
        return new AssignStatement(ident, val, t);
    }

    Statement* parseReturnStatement(){
        token::Token t = curTok;
        nextToken();
        Expression* e = parseExpression(LOWEST);

        return new ReturnStatement(e,t);
    }
    Statement* parseIfStatement(){
        token::Token t =curTok;
        nextToken();
        Expression* cond = parseExpression(LOWEST);
        checkProperIndent();
        
        Program p = std::move(parseBlock());
        if(curTok.type == token::ELSE){
            if(checkProperIndent()){
                token::Token tok=token::Token(token::ELSE, "else");
                Program pr = parseBlock();
                ElseStatement* el = new ElseStatement(pr,tok);
                return new IfStatement(cond,p,el,t);
            }
        }
        return new IfStatement(cond,p,t);
    }
    Program parseBlock(){
        Program prog =Program();
        while(curTok.type != token::DEDENT && curTok.type != token::EOF_){
            if(curTok.type == token::NEWLINE){
                nextToken();
                continue;
            }
            Statement* stmt = parseStatement();
            if (stmt != nullptr){
                prog.statements.push_back(stmt);
            }
            nextToken();
        }

        return std::move(prog);
    }
    Statement* parseStatement(){
        if (curTok.type == token::IDENTIF){
            if (nextTok.type == token::ASSIGN){
                return parseAssignStatement();
            }
            else{
                errors.push_back(peekError(token::ASSIGN));
            }
        }
        else if(curTok.type == token::RETURN){
            return parseReturnStatement();
        }
        else if(curTok.type == token::IF){
            return parseIfStatement();
        }
        else if(curTok.type == token::DEF){
            return parseDefStatement();
        }
        return nullptr;
    }

    std::vector<Identifier*> parseParameters(){
        std::vector<Identifier*> paras;
        
        if (nextTok.type == token::RPARAN){
            nextToken();
            return paras;
        }
        nextToken();
        paras.push_back(new Identifier(curTok));

        while(nextTok.type==token::COMMA){
            nextToken();
            nextToken();
            paras.push_back(new Identifier(curTok));
        }

        if(!expectPeek(token::RPARAN)){
            paras.clear();
            token::Token t = token::Token(token::ILLEGAL,"");
            paras.push_back(new Identifier(t));
            return paras;
        }

        return paras;
    }

    Statement* parseDefStatement(){
        token::Token t = curTok;
        if(!expectPeek(token::IDENTIF)){
            return nullptr;
        }
        std::string n = curTok.literal;
        if (!expectPeek(token::LPARAN)){
            return nullptr;
        } 

        std::vector<Identifier*> paras = parseParameters();
        checkProperIndent();
        Program p = parseBlock();

        return new DefStatement(n,paras,p,t);
    }
    // Expressions
    Expression* parseIdentifier(){
        return new Identifier(curTok);
    }
    Expression* parseInteger(){
        try
        {
            return new Integer(curTok,std::stoi(curTok.literal));
        }
        catch(const std::exception& e)
        {
            errors.push_back(peekError(token::INT));
            return nullptr;
        }
        
    }
    Expression* parseGroupExpression(){
        nextToken();

        auto exp = parseExpression(LOWEST);

        if (nextTok.type != token::RPARAN){
            return nullptr;
        }
        nextToken();
        return exp;
    }
    Expression* parsePrefixExpression(){
        std::string op = curTok.literal;
        token::Token t = curTok;
        nextToken();

        Expression* e = parseExpression(PREFIX);
        return new PrefixExpression(op, e,t);
    }

    Expression* parseInfixExpression(Expression* left){
        InfixExpression* infix = new InfixExpression;
        infix->leftValue= left;
        infix->tok = curTok;
        infix->operator_ = curTok.literal;
        precedence prec = curPrecedence();
        nextToken();

        infix->rightValue = parseExpression(prec);
        return infix;
    }

    Expression* parseCallExpression(Expression* left){
        token::Token tok = curTok;
        if(nextTok.type == token::RPARAN){
            nextToken();
            return new CallExpression(left, curTok);
        }
        nextToken();
        std::vector<Expression*> args;
        args.push_back(parseExpression(LOWEST));
        while(nextTok.type == token::COMMA){
            nextToken();
            nextToken();
            args.push_back(parseExpression(LOWEST));
        }
        expectPeek(token::RPARAN);
        return new CallExpression(left,args,tok);
    }

    Expression* parseExpression(precedence prec){
        auto prefix = PrefixParseFns.find(curTok.type);
        if(prefix == PrefixParseFns.end()){
            return nullptr;
        }
        Expression* leftExp = prefix->second();
        while (nextTok.type != token::NEWLINE && prec < peekPrecedence()){
            auto infix = InfixParseFns.find(nextTok.type);
            if (infix == InfixParseFns.end()){
                return leftExp;
            }
            nextToken();
            leftExp = infix->second(leftExp);
        }
        return leftExp;
    }
    //Main program loop
    Program parseProgram(){
        Program prog =Program();
        while(curTok.type != token::EOF_){
            Statement* stmt = parseStatement();
            if (stmt != nullptr){
                prog.statements.push_back(stmt);
            }
            nextToken();
        }
        return std::move(prog);
    }
    void printErrors(){
        for(const std::string& err : errors){
            std::cout<<err<<"\n";
        }
    }
    void registerPrefix(token::Type t, PrefixParseFn fn){
        PrefixParseFns[t] = fn;
    } 
    void registerInfix(token::Type t, InfixParseFn fn){
        InfixParseFns[t] = fn;
    }
};



#endif