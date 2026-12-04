#include "command_interface.hpp"

#include <iostream>

namespace acxius {
    std::string CommandInterface::read(){
        std::string input;

        std::cout << "acxius> ";
        std::getline(std::cin, input);

        return input;
    }
}