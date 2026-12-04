#include "command/command_interface.hpp"
#include "command/command_parser.hpp"
#include "definitions/definition_registry.hpp"

#include <iostream>

int main() {
    acxius::CommandInterface commandInterface;
    acxius::CommandParser parser;
    acxius::DefinitionRegistry registry;

    while (true) {
        std::string input = commandInterface.read();

        if (input == "exit") {
            std::cout << "Acxius AI terminated." << std::endl;
            break;
        }

        try {
            auto command = parser.parse(input);

            if (command.operation == "define") {
                registry.registerDefinition(command);

                std::cout << "Resource registered: "
                          << command.resource << std::endl;
            }
        } catch (const std::exception& error) {
            std::cerr << "Error: " << error.what() << std::endl;
        }
    }

    return 0;
}