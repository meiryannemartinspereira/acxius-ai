#include "command/command_parser.hpp"

#include <iostream>

int main() {
    acxius::CommandParser parser;

    auto command = parser.parse(
        "define Person(name, age, phone)"
    );

    std::cout << "Operation: " << command.operation << std::endl;
    std::cout << "Resource: " << command.resource << std::endl;

    std::cout << "Fields: " << std::endl;

    for (const auto& field : command.fields) {
        std::cout << "- " << field << std::endl;
    }

    return 0;
}
