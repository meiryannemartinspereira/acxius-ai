#include "command_parser.hpp"

#include <sstream>
#include <stdexcept>

namespace acxius {

Command CommandParser::parse(const std::string& input) {
    Command command;

    std::istringstream stream(input);
    std::string declaration;

    stream >> command.operation;
    std::getline(stream >> std::ws, declaration);

    auto opening = declaration.find('(');
    auto closing = declaration.find(')');

    if (opening == std::string::npos || closing == std::string::npos || closing < opening) {
        throw std::invalid_argument("Invalid command syntax");
    }

    command.resource = declaration.substr(0, opening);

    std::string fields = declaration.substr(opening + 1, closing - opening - 1);
    std::istringstream fieldStream(fields);

    std::string field;

    while (std::getline(fieldStream, field, ',')) {
        auto start = field.find_first_not_of(" \t");
        auto end = field.find_last_not_of(" \t");

        if (start != std::string::npos) {
            command.fields.push_back(field.substr(start, end - start + 1));
        }
    }

    return command;
}

}