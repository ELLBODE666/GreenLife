#ifndef FUNCTIONS_MAIN_HPP
#define FUNCTIONS_MAIN_HPP

#include <iostream>

#include "../../structs/structs.hpp"

namespace funcMain
{
    std::string clainUnderlineBar();

    std::string pressEnter();

    void dataConversor(std::string&, Data);

    void contactConversor(std::string&, int, int);
}

#endif