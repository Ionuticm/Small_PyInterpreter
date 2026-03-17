#include <iostream>
#include <string>


#include "Evaluator/Evaluator.h"
#include <iostream>

#include <string>
#include <fstream>
#include <sstream>

int main(){
    std::ifstream file("python.txt");
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string contents = buffer.str();


    Lexer lex(contents);

    Parser pars(&lex);
    Program prog = pars.parseProgram();
    pars.printErrors();
//    for(Statement* st : prog.statements){
//        if(st) std::cout << st->TokenLiteral() << "\n";
//        else   std::cout << "null statement\n";
//    }

    Evaluator eval;
    Environment* testEnv= new Environment();
    
    Object* result = eval.EvalProgram(&prog, testEnv);

    if(result == nullptr){
        std::cout << "result is nullptr\n";
    } else {
        std::cout << result->Inspect() << "\n";
    }

    file.close();

    return 0;
}