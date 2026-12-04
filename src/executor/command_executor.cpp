#include "command_executor.hpp"

#include <iostream>

namespace acxius {

void CommandExecutor::run() {
    while (true) {
        std::string input = commandInterface.read();

        if (input == "exit") {
            std::cout << "Acxius AI terminated." << std::endl;
            break;
        }

        try {
            auto command = parser.parse(input);
            execute(command);
        } catch (const std::exception& error) {
            std::cerr << "Error: " << error.what() << std::endl;
        }
    }
}

void CommandExecutor::execute(const Command& command) {
    if (command.operation == "define") {
        registry.registerDefinition(command);

        std::cout << "Resource registered: "
                  << command.resource << std::endl;
    }

    if (command.operation == "get") {
        const auto& fields = registry.getFields(command.resource);

        std::cout << command.resource << ": ";

        for (std::size_t i = 0; i < fields.size(); i++) {
            if (i > 0) {
                std::cout << ", ";
            }

            std::cout << fields[i];
        }

        std::cout << std::endl;
    }
}

}
