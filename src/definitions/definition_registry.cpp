#include "definition_registry.hpp"

#include <stdexcept>

namespace acxius {

void DefinitionRegistry::registerDefinition(const Resource& resource) {
    if (definitions.find(resource.name) != definitions.end()) {
        throw std::invalid_argument("Resource already defined");
    }

    definitions[resource.name] = resource;
}

bool DefinitionRegistry::contains(const std::string& resource) const {
    return definitions.find(resource) != definitions.end();
}

const Resource& DefinitionRegistry::getResource(
    const std::string& resource
) const {
    auto definition = definitions.find(resource);

    if (definition == definitions.end()) {
        throw std::invalid_argument("Resource not defined");
    }

    return definition->second;
}

}
