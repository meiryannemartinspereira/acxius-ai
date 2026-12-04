#pragma once

#include "../command/command.hpp"

#include <map>
#include <string>
#include <vector>

namespace acxius {
    class DefinitionRegistry {
        public:
            void registerDefinition(const Command& command);

            bool contains(const std::string& resource) const;

            const std::vector<std::string>& getFields(
                const std::string& resource
            ) const;

        private:
            std::map<std::string, std::vector<std::string>> definitions;
    };
}