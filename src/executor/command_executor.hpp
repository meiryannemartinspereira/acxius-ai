#pragma once

#include "../command/command_interface.hpp"
#include "../command/command_parser.hpp"
#include "../definitions/definition_registry.hpp"

namespace acxius {

class CommandExecutor {
public:
    void run();

private:
    CommandInterface commandInterface;
    CommandParser parser;
    DefinitionRegistry registry;

    void execute(const Command& command);
};

}
