#pragma once

#include "command.hpp"
#include <string>

namespace acxius {
    class CommandParser {
        public:
            Command parse(const std::string& input);
    };
}