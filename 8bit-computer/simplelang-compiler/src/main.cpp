#include <iostream>
#include <fstream>
#include <sstream>
#include "lexer.h"
#include "parser.h"
#include "ast.h"
 

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cout << "Usage: ./compiler file.sl\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string source = buffer.str();

    Lexer lexer(source);

    Token token;

    do {
        token = lexer.getNextToken();
        std::cout << "Token: " << token.type 
                  << "  Value: " << token.value << std::endl;

    } while (token.type != TOKEN_EOF);

    return 0;
}


