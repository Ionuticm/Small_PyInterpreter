#ifndef  OBJECT_H
#define OBJECT_H

#include <iostream>
#include "../ast/ast.h"
#include "Environment.h"
namespace Objects{
    using Type = std::string;
    const Type INTEGER  = "INTEGER";
    const Type BOOLEAN  = "BOOLEAN";
    const Type NULL_    = "NULL";
    const Type FUNCTION = "FUNCTION";
    const Type RETURN_= "RETURN_VAL";
};
struct Object{
    virtual std::string Type() = 0;
    virtual std::string Inspect() = 0;
    virtual ~Object() {}
};

struct Function: public Object{
    Program* body;
    std::vector<Identifier*> paras;
    Environment* enclosed;
    std::string name;
    
    Function(Program* b, std::vector<Identifier*>& p, Environment* e, std::string n)
    :body(b), paras(p), enclosed(e), name(n){}

    std::string Type(){
        return Objects::FUNCTION;
    }

    std::string Inspect(){
        std::string inspect = "Def";
        inspect+="(";
        int i =0;
        for(Identifier* id : paras){
            if(i==0){
                inspect+=id->name;
                i++;
            }
            inspect+=","+id->name;
        }
        inspect+=")";

        for(Statement* s : body->statements){
            inspect += s->TokenLiteral();
        }

        return "";
    }

};

struct IntegerObj: public Object{
    int value;

    IntegerObj(int val)
    :value(val) {}

    std::string Type(){
        return Objects::INTEGER;
    }
    std::string Inspect(){
        return std::to_string(value);
    }
};

struct Boolean : public Object{
    bool value;

    Boolean(bool val)
    :value(val){}

    std::string Type(){
        return Objects::BOOLEAN;
    }
    std::string Inspect(){
        if(value){
            return "True";
        }
        else{
            return "False";
        }
    }
};

struct Null : public Object{
    std::string Type(){
        return Objects::NULL_;
    }
    std::string Inspect(){
        return "NULL";
    }
};

struct ReturnObject : Object{
    Object* value;

    ReturnObject(Object* obj):value(obj){}

    std::string Type(){
        return Objects::RETURN_;
    }

    std::string Inspect(){
        return value->Inspect();
    }
};

#endif