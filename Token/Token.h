#ifndef TOKEN_H
#define TOKEN_H

#include <iostream>
#include <string>
#include <unordered_map>


namespace token {
    using Type = std::string;

    const Type ILLEGAL = "ILLEGAL";
    const Type EOF_    = "EOF";
    const Type NEWLINE = "NEWLINE";

    const Type IDENTIF = "IDENTIF";
    const Type INT     = "INT";
    const Type INDENT  = "INDENT";
    const Type DEDENT  = "DEDENT";
    
    const Type ASSIGN  = "=";
    const Type MINUS   = "-";
    const Type ADDITION= "+";
    const Type NOT     = "!";
    const Type MULTIPLY= "*";
    const Type DIVIDE  = "/";

    const Type COMMA   = ",";
    const Type COLON   = ":";

    const Type EQ      = "==";
    const Type NOTEQ   = "!=";
    const Type LT      = "<";
    const Type GT      = ">";

    const Type LPARAN  = "(";
    const Type RPARAN  = ")";
    const Type LBRACE  = "{";
    const Type RBRACE  = "}";

    //Keywords
    const Type DEF     = "DEF";
    const Type RETURN  = "RETURN";
    const Type IF      = "IF";
    const Type ELIF    = "ELIF";
    const Type ELSE    = "ELSE";

    struct Token{
        Type type;
        std::string literal;

        Token():type(""),literal(""){};

        Token(Type t, const std::string& lit="")
            :type(t), literal(lit){}
    };

    inline std::unordered_map<std::string, Type> keywords={
        {"return", "RETURN"},
        {"def", "DEF"},
        {"if", "IF"},
        {"elif", "ELIF"},
        {"else", "ELSE"}
    };

    token::Type LookUpIdent(const std::string& lit){
        auto literal = keywords.find(lit);
        if (literal != keywords.end()){
            return literal->second;
        }
        return IDENTIF;
    }


};


#endif