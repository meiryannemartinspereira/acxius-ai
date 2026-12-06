#include "resource_builder.hpp"

namespace acxius {

Resource ResourceBuilder::build(const Command& command) const {
    Resource resource;
    resource.name = command.resource;

    for (const auto& field : command.fields) {
        resource.fields.push_back({
            field,
            FieldType::Unknown
        });
    }

    return resource;
}

}
