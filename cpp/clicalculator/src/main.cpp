#include <iostream>
#include <string>

#include "options.hpp"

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
    Options::init_options(argc, argv);
    auto options = Options::get_options();

    if (options.help()) {
        std::cout << options.get_help() << std::endl;
        return 0;
    }

    if (options.version()) {
        std::cout << options.get_version() << std::endl;
        return 0;
    }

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
            if (options.color()) {
                std::cerr << "\e[31mError\e[m: " << e.what() << std::endl;
                std::cerr << e.render_pretty(line, "\e[33m|\e[m ") << std::endl;
            }
            else {
                std::cerr << "Error: " << e.what() << std::endl;
                std::cerr << e.render_pretty(line, "| ") << std::endl;
            }
        }
        catch (std::exception& e) {
            if (options.color()) {
                std::cerr << "\e[31mError\e[m: " << e.what() << std::endl;
            }
            else {
                std::cerr << "Error: " << e.what() << std::endl;
            }
        }
    }
    return 0;
}
