#include "options.hpp"

#include <cxxopts.hpp>

Options Options::instance = Options();

void Options::init_options(int argc, char** argv) {
    cxxopts::Options options("CLICalculator", "CLI interactive calculator");
    options.add_options()
        ("help", "Print help")
        ("version", "Print version")
        ("color", "Use color", cxxopts::value<bool>()->default_value("true"))
    ;

    auto result = options.parse(argc, argv);

    instance.option_help = result["help"].as<bool>();
    instance.option_version = result["version"].as<bool>();
    instance.option_color = result["color"].as<bool>();
    instance.help_string = options.help();
    instance.version_string = options.program() + " " + VERSION;
}

const Options& Options::get_options() noexcept {
    return instance;
}

bool Options::help() const noexcept {
    return option_help;
}

bool Options::version() const noexcept {
    return option_version;
}

bool Options::color() const noexcept {
    return option_color;
}

const std::string& Options::get_help() const noexcept {
    return help_string;
}

const std::string& Options::get_version() const noexcept {
    return version_string;
}
