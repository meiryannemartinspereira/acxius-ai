#include "command/command_interface.hpp"
#include "command/command_parser.hpp"

#include <iostream>

int main() {
    acxius::CommandInterface commandInterface;
    acxius::CommandParser parser;

    std::string input = commandInterface.read();

    try {
        auto command = parser.parse(input);

        std::cout << "Operation: " << command.operation << std::endl;
        std::cout << "Resource: " << command.resource << std::endl;

        std::cout << "Fields:" << std::endl;

        for (const auto& field : command.fields) {
            std::cout << "- " << field << std::endl;
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}