#pragma once

#include "resource.hpp"
#include "../command/command.hpp"

namespace acxius {

class ResourceBuilder {
public:
    Resource build(const Command& command) const;
};

}
