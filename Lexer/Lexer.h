#ifndef LEXER_H
#define LEXER_H

#include <iostream>
#include <cctype>

#include "..\Token\Token.h"
#include <queue>


struct Lexer{
    std::string input;
    size_t position;
    size_t readPosition;
    int indentLevel;
    std::queue<token::Token> q;
    char ch;

    Lexer(const std::string& input)
    : input(input), position(0), readPosition(0),indentLevel(0), ch(0) {
        readChar();
}
    void readChar(){
        if (readPosition >= input.size())
            ch = '\0';
        else{
            ch = input[readPosition];
        }
        position = readPosition;
        readPosition++;
    }

    char peekNext(){
        if(readPosition >= input.size()){
            return 0;
        }
        else {
            return input[readPosition];
        }
    }
    std::string readIdentifier(){
        size_t wordStart = position;
        while (peekNext()!= '\0' && !(peekNext() == ' ') && isalnum(peekNext())){
            readChar();
        }
        size_t length = readPosition- wordStart;
        return input.substr(wordStart, length);
    }

    int countTabs(){
        if(peekNext() != '\t'){
            return 0;
        }
        readChar();
        int count = 1;
        while (peekNext() == '\t'){
            readChar();
            ++count;
        }
        return count;
    }

    std::string readNum(){
        size_t numStart = position;
        while(std::isdigit(peekNext()) ){
            readChar();
        }
        size_t length = readPosition - numStart;
        return input.substr(numStart, length); 
    }
    void skipWhiteSpace(){
        while (ch == ' ' || ch == '\r'){
            readChar();
        }
    }

    token::Token nextToken(){
        token::Token tok = token::Token();
        skipWhiteSpace();

        if (!q.empty()){
            token::Token t = q.front();
            q.pop();
            return t;
        }

        switch (ch){
        case '\n':{
            int tabs = countTabs();
            tok = (token::Token(token::NEWLINE,"\n")); 
            if (tabs < indentLevel){
                for(int i = 0; i < indentLevel - tabs ; i++)
                    q.push(token::Token(token::DEDENT, ""));
                    tok = q.front();
                    q.pop();
                indentLevel = tabs;
                
            }
            else if(tabs > indentLevel){
                q.push(token::Token(token::INDENT, "\t"));
                indentLevel = tabs;
            }
        
        break;
        }
        case '\0':{
            tok = token::Token(token::EOF_, "EOF");
            break;
        }
        case '=':{
            if(peekNext() == '='){
                readChar();
                tok = token::Token(token::EQ, "==");
            }
            else
                tok = token::Token(token::ASSIGN, "=");
            break;
        }
        case '!':{
            if(peekNext() == '='){
                readChar();
                tok = token::Token(token::NOTEQ, "!=");
            }
            else
                tok = token::Token(token::NOT, "!");
            break;
        }
        case '-':{
            tok = token::Token(token::MINUS, "-");
            break;
        }
        case '+':{
            tok = token::Token(token::ADDITION, "+");
            break;
        }
        case '*':{
            tok = token::Token(token::MULTIPLY, "*");
            break;
        }
        case '/':{
            tok = token::Token(token::DIVIDE, "/");
            break;
        }
        case '(':{
            tok = token::Token(token::LPARAN, "(");
            break;
        }
        case ')':{
            tok = token::Token(token::RPARAN, ")");
            break;
        }
        case '{':{
            tok = token::Token(token::LBRACE, "{");
            break;
        }
        case '}':{
            tok = token::Token(token::RBRACE, "}");
            break;
        }
        case ',':{
            tok = token::Token(token::COMMA, ",");
            break;
        }
        case '<':{
            tok = token::Token(token::LT, "<");
            break;
        }
        case '>':{
            tok = token::Token(token::GT, ">");
            break;
        }
        case ':':{
            tok = token::Token(token::COLON, ":");
            break;
        }
        default:{
            if (std::isalpha(ch)){
                std::string lit= readIdentifier();
                token::Type type = token::LookUpIdent(lit);
                tok = token::Token(type, lit);
            }
            else if(std::isdigit(ch)){
                std::string num = readNum();
                tok = token::Token(token::INT, num);
            }
            else{
                tok = token::Token(token::ILLEGAL, std::string(1,ch));
            }
            break;
            }
        }
        readChar();
        return tok;
    }
};


#endif