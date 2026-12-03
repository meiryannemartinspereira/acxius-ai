#pragma once

#include <string>
#include <vector>

namespace acxius {
    struct Command
    {
        std::string operation;
        std::string resource;
        std::vector<std::string> fields;
    };
    
}

