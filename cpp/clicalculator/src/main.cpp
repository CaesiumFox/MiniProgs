#include <iostream>
#include <string>

#include <cxxopts.hpp>

#include "exceptions.hpp"
#include "parser.hpp"

template<char... C>
constexpr bool any_of(char c) {
    return ((c == C) || ...);
}

bool is_empty(const std::string& line) {
    for (char c: line) {
        if (!any_of<' ', '\t', '\f', '\v', '\n', '\r'>(c))
            return false;
    }
    return true;
}

int main(int argc, char** argv) {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (is_empty(line)) {
            continue;
        }

        Parser parser(line);

        try {
            auto tree = parser.parse();
            double result = tree->evaluate();
            std::cout << result << std::endl;
        }
        catch (CalculatorException& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            std::cerr << e.render_pretty(line, "> ") << std::endl;
        }
        catch (std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    return 0;
}
