#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H 

#include <unordered_map>
#include <string>
struct Object;


struct Environment{
    
    Environment (Environment* env = nullptr):enclosing(env){}

    ~Environment(){}

    void define(const std::string& name, Object* value){
        auto it = this->values.find(name);
        if(it != values.end()){
            it->second = value;
        }
        else{
            values.emplace(name, value);
        }
    }
    Object* get(const std::string& name){
        auto it = this->values.find(name);
        if(it != values.end()){
            return it->second;
        }
        else if(enclosing){
            return enclosing->get(name);
        }
        return nullptr;
    }
    bool assign(const std::string& name, Object* value){
        auto it = this->values.find(name);
        if(it != values.end()){
            return true;
        }
        else if (enclosing){
            return enclosing->assign(name, value);
        }
        
        return false;
    }


    private:
    std::unordered_map<std::string, Object*> values;
    Environment* enclosing;
};

#endif