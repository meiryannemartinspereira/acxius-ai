#pragma once

#include <string>
#include <vector>

namespace acxius {

enum class FieldType {
    Unknown,
    UUID,
    String,
    Integer,
    Decimal,
    Boolean
};

struct ResourceField {
    std::string name;
    FieldType type;
};

struct Resource {
    std::string name;
    std::vector<ResourceField> fields;
};

}
