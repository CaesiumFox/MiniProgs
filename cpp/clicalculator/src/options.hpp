#pragma once
#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <string>

class Options {
public:
    static constexpr std::string VERSION = "0.1";

    static void init_options(int argc, char** argv);
    static const Options& get_options() noexcept;

    bool help() const noexcept;
    bool version() const noexcept;
    bool color() const noexcept;
    const std::string& get_help() const noexcept;
    const std::string& get_version() const noexcept;

private:
    static Options instance;

    bool option_help;
    bool option_version;
    bool option_color;
    std::string help_string;
    std::string version_string;
};

#endif // include guard
