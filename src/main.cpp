#include "command/command_interface.hpp"
#include "command/command_parser.hpp"

#include <iostream>

int main() {
    acxius::CommandInterface commandInterface;
    acxius::CommandParser parser;

    while (true) {
        std::string input = commandInterface.read();

        if (input == "exit") {
            std::cout << "Acxius AI terminated." << std::endl;
            break;
        }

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
        }
    }

    return 0;
}