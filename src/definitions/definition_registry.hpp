#pragma once

#include "../resources/resource.hpp"

#include <map>
#include <string>

namespace acxius {

class DefinitionRegistry {
public:
    void registerDefinition(const Resource& resource);

    bool contains(const std::string& resource) const;

    const Resource& getResource(const std::string& resource) const;

private:
    std::map<std::string, Resource> definitions;
};

}
