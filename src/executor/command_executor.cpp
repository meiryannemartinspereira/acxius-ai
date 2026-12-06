#include "command_executor.hpp"

#include "../resources/resource.hpp"

#include <iostream>
#include <stdexcept>

namespace acxius {

void CommandExecutor::run() {
    while (true) {
        std::string input = commandInterface.read();

        if (input == "exit") {
            break;
        }

        try {
            Command command = parser.parse(input);
            execute(command);
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

void CommandExecutor::execute(const Command& command) {
    if (command.operation == "define") {
        Resource resource;
        resource.name = command.resource;

        for (const auto& field : command.fields) {
            resource.fields.push_back({field, FieldType::Unknown});
        }

        registry.registerDefinition(resource);

        std::cout << "Resource registered: " << resource.name << '\n';
    }

    if (command.operation == "get") {
        const Resource& resource = registry.getResource(command.resource);

        std::cout << "Resource: " << resource.name << '\n';

        for (const auto& field : resource.fields) {
            std::cout << "- " << field.name << '\n';
        }
    }
}

}
