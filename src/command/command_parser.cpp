#include "command_parser.hpp"

#include <cctype>
#include <sstream>
#include <stdexcept>

namespace acxius {

Command CommandParser::parse(const std::string& input) {
    Command command;

    std::istringstream stream(input);
    std::string declaration;

    if (!(stream >> command.operation)) {
        throw std::invalid_argument("Missing operation");
    }

    if (command.operation == "get") {
        std::string extra;

        if (!(stream >> command.resource)) {
            throw std::invalid_argument("Missing resource name");
        }

        if (stream >> extra) {
            throw std::invalid_argument("Invalid command syntax");
        }

        for (char character : command.resource) {
            if (!std::isalnum(static_cast<unsigned char>(character)) &&
                character != '_') {
                throw std::invalid_argument("Invalid resource name");
            }
        }

        return command;
    }

    if (command.operation != "define") {
        throw std::invalid_argument("Unsupported operation");
    }

    std::getline(stream >> std::ws, declaration);

    auto opening = declaration.find('(');
    auto closing = declaration.find(')');

    if (opening == std::string::npos ||
        closing == std::string::npos ||
        closing < opening) {
        throw std::invalid_argument("Invalid command syntax");
    }

    if (declaration.find('(', opening + 1) != std::string::npos ||
        declaration.find(')', closing + 1) != std::string::npos ||
        closing != declaration.size() - 1) {
        throw std::invalid_argument("Invalid command syntax");
    }

    command.resource = declaration.substr(0, opening);

    if (command.resource.empty()) {
        throw std::invalid_argument("Missing resource name");
    }

    for (char character : command.resource) {
        if (!std::isalnum(static_cast<unsigned char>(character)) &&
            character != '_') {
            throw std::invalid_argument("Invalid resource name");
        }
    }

    std::string fields = declaration.substr(
        opening + 1,
        closing - opening - 1
    );

    std::istringstream fieldStream(fields);
    std::string field;

    while (std::getline(fieldStream, field, ',')) {
        auto start = field.find_first_not_of(" \t");
        auto end = field.find_last_not_of(" \t");

        if (start == std::string::npos) {
            throw std::invalid_argument("Empty field");
        }

        field = field.substr(start, end - start + 1);

        for (char character : field) {
            if (!std::isalnum(static_cast<unsigned char>(character)) &&
                character != '_') {
                throw std::invalid_argument("Invalid field name");
            }
        }

        command.fields.push_back(field);
    }

    if (command.fields.empty()) {
        throw std::invalid_argument("At least one field is required");
    }

    return command;
}

}
