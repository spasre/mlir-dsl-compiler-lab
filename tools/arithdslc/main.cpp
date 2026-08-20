#include "arithdsl/AST/ASTPrinter.h"
#include "arithdsl/Parser/Parser.h"

#include <iostream>
#include <string>

int main() {
    const std::string source =
        "a = 10 + 20 * 5\n"
        "b = (3 + 7) * (10 - 2)\n";

    try {
        arithdsl::Parser parser(source);
        auto program = parser.parseProgram();
        arithdsl::printAST(*program, std::cout);
    } catch (const std::exception &ex) {
        std::cerr << "Parse error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
