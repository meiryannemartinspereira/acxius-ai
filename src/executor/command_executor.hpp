#pragma once

#include "../command/command_interface.hpp"
#include "../command/command_parser.hpp"
#include "../definitions/definition_registry.hpp"
#include "../resources/resource_builder.hpp"

namespace acxius {

class CommandExecutor {
public:
    void run();

private:
    CommandInterface commandInterface;
    CommandParser parser;
    ResourceBuilder resourceBuilder;
    DefinitionRegistry registry;

    void execute(const Command& command);
};

}
