#include "command/command_parser.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    acxius::CommandParser parser;
    int failures = 0;

    std::vector<std::string> validCommands = {
        "define Person(name, age, phone)"
    };

    std::vector<std::string> invalidCommands = {
        "create Person(name)",
        "define (name, age)",
        "define Person(name, age",
        "define Person(name,,age)",
        "define Person()"
    };

    for (const auto& input : validCommands) {
        try {
            parser.parse(input);
            std::cout << "[PASS] " << input << std::endl;
        } catch (const std::exception& error) {
            std::cout << "[FAIL] " << input << ": " << error.what() << std::endl;
            failures++;
        }
    }

    for (const auto& input : invalidCommands) {
        try {
            parser.parse(input);
            std::cout << "[FAIL] " << input << " was accepted" << std::endl;
            failures++;
        } catch (const std::invalid_argument&) {
            std::cout << "[PASS] " << input << " was rejected" << std::endl;
        }
    }

    std::cout << "\nFailures: " << failures << std::endl;

    return failures == 0 ? 0 : 1;
}
