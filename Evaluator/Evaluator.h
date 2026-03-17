#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <iostream>
#include "../Object/Object.h"
#include "../Parser/Parser.h"
#include "../Object/Environment.h"

Null* NULL_ = new Null();
Boolean* TRUE = new Boolean(true);
Boolean* FALSE = new Boolean(false);

struct Evaluator{

    Object* EvalInfixExpression(std::string& op, Object* left, Object* right){
        if(left->Type() == Objects::INTEGER && right->Type() == Objects::INTEGER){
            return EvalIntegerInfixExpression(op,left,right);
        }
        else{
            return NULL_;
        }
    }

    Object* EvalIntegerInfixExpression(std::string& operator_, Object* left, Object* right){
        auto* l = dynamic_cast<IntegerObj*>(left);
        auto* r = dynamic_cast<IntegerObj*>(right);
        char op = operator_[0];
        int lval = l->value;
        int rval = r->value;

        switch(op){
            case '+':{
                return new IntegerObj(lval + rval);
                break;
            }
            case '-':{
                return new IntegerObj(lval - rval);
                break;
            }
            case '/':{
                return new IntegerObj(lval / rval);
                break;
            }
            case '*':{
                return new IntegerObj(lval * rval);
                break;
            }
            default:
                return NULL_;
        }
    }
    Object* EvalTruthy (Expression* cond, Environment* env){
        if(auto* infix = dynamic_cast<InfixExpression*>(cond)){
            return EvalTruthyInfix(infix, env);
        }
        else{
            return NULL_;
        }
    }

    int checkValidOperator(std::string op){
        if(op[0]== '='){
            if(op[1]== '='){
                return 1;
            }
        }
        else if(op[0]== '!'){
            if(op[1]== '='){
                return 2;
            }
        }
        else if(op[0]=='<'){
            return 3;
        }
        else if(op[0]=='>'){
            return 4;
        }
        return -1;
    }

    Object* EvalTruthyInfix(InfixExpression* cond, Environment* env){

        IntegerObj* lObj =dynamic_cast<IntegerObj*>(Eval(cond->leftValue, env));
        IntegerObj* rObj =dynamic_cast<IntegerObj*>(Eval(cond->rightValue,env));
        
        switch(checkValidOperator(cond->operator_)){
            case 1:{
                if(lObj->value == rObj->value){
                    return TRUE;
                }
                else{
                    return FALSE;
                }
            }
            case 2:{
                if(lObj->value != rObj->value){
                    return TRUE;
                }
                else {
                    return FALSE;
                }
            }
            case 3:{
                if(lObj->value < rObj->value){
                    return TRUE;
                }
                else {
                    return FALSE;
                }
            }
            case 4:{
                if(lObj->value > rObj->value){
                    return TRUE;
                }
                else {
                    return FALSE;
                }
            }
            default:
                return NULL_;
        }
    }

    Object* EvalStatements (std::vector<Statement*> stmts, Environment* env){
        Object * result = NULL_;
        for(Statement* stmt : stmts){
            result = Eval(stmt, env);
            if(result->Type() == Objects::RETURN_){
                return dynamic_cast<ReturnObject*>(result)->value;
            }
        }
        return result;
    }

    Object* EvalProgram (Program* prog, Environment* env){
        Object* result = NULL_;
        result = EvalStatements(prog->statements, env);
        if(result->Type() == Objects::RETURN_){
            return result;
        }
        return result;
    }
    Object* EvalIfStatement(Program prog, Environment* env){
        Object * result = NULL_;
        for(Statement* stmt : prog.statements){
            result = Eval(stmt, env);
            if(result->Type() == Objects::RETURN_)
                return result;
        }
        return result;
    }
    Environment* FunctionEnv(Function* fn, std::vector<Expression*>& args, Environment* callerEnv){
        Environment* localEnv = new Environment(fn->enclosed);
        int i=0;
        for(Expression* arg : args){
            std::string paramName = fn->paras.at(i)->name;
            Object* argVal = Eval(arg, callerEnv);
            localEnv->define(paramName,argVal);
            i++;
        }
        return localEnv;
    }
    Object* Eval(Node* astNode, Environment* env){
        switch(astNode->type){
            case(NodeType::Function):{
                auto* fn = dynamic_cast<DefStatement*>(astNode);
                Environment* enclosed = new Environment(env);

                Function* func = new Function(&fn->program, fn->paras, enclosed, fn->name);
                env->define(fn->name,func);
                func->enclosed->define(fn->name, func);
                return func;
            }
            case(NodeType::Call):{
                auto* call = dynamic_cast<CallExpression*>(astNode);
                auto* nameExpr = dynamic_cast<Identifier*>(call->name);

                std::string name = nameExpr->name;
                Object* fnCallGet = env->get(name);

                if(fnCallGet == nullptr){
                    std::cout << "undefined function: " << name << "\n";
                    return NULL_;
                }
                Function* fn = dynamic_cast<Function*>(fnCallGet);
                if(fn == nullptr){
                    std::cout << name << " is not a function\n";
                    return NULL_;
                }

                Environment* callEnv = FunctionEnv(fn, call->arguments, env); 
                Object* result = NULL_;
    
                result = EvalProgram(fn->body, callEnv);
                if (result->Type() == Objects::RETURN_){
                    return dynamic_cast<ReturnObject*>(result)->value;
                }
                return result;
            }
            case(NodeType::Return):{
                auto* ret = dynamic_cast<ReturnStatement*>(astNode);
                Object* val = Eval(ret->value,env);
                return new ReturnObject(val);
            }
            case(NodeType::Assign):{
                auto* a = dynamic_cast<AssignStatement*>(astNode);
                std::string name = a->name->name;
                auto* val = a->value;

                Object* objVal = Eval(val, env);

                if(!env->assign(name, objVal)){
                    env->define(name, objVal);
                }
                return NULL_;
            }
            case (NodeType::Infix):{
                auto* i = dynamic_cast<InfixExpression*>(astNode);
                auto* left = Eval(i->leftValue, env);
                auto* right = Eval(i->rightValue, env);
                return EvalInfixExpression(i->operator_,left,right);
            }
            case (NodeType::Int):{
                auto* i = dynamic_cast<Integer*>(astNode);
                return new IntegerObj(i->value);
            }
            case (NodeType::Name):{
                auto* n = dynamic_cast<Identifier*>(astNode);
                    Object* obj = env->get(n->name);
                if(obj == nullptr){
                    return NULL_;
                }
                return env->get(n->name);
            }
            case (NodeType::If):{
                auto* if_ = dynamic_cast<IfStatement*>(astNode);

                auto* cond = if_->condition;
                
                Object* result = NULL_;

                if(EvalTruthy(cond,env) == TRUE){
                    result = EvalIfStatement(if_->program,env);
                }
                else if (if_->else_ != nullptr){
                    result = EvalIfStatement(if_->else_->program,env);
                }
                return result;
            }
            default:{
                return nullptr;
            }
        }
    }
};

#endif