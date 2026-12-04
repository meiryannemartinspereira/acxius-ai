#include "definition_registry.hpp"

#include <stdexcept>

namespace acxius {

void DefinitionRegistry::registerDefinition(const Command& command) {
    if (definitions.find(command.resource) != definitions.end()) {
        throw std::invalid_argument("Resource already defined");
    }

    definitions[command.resource] = command.fields;
}

bool DefinitionRegistry::contains(const std::string& resource) const {
    return definitions.find(resource) != definitions.end();
}

const std::vector<std::string>& DefinitionRegistry::getFields(
    const std::string& resource
) const {
    auto definition = definitions.find(resource);

    if (definition == definitions.end()) {
        throw std::invalid_argument("Resource not defined");
    }

    return definition->second;
}

}