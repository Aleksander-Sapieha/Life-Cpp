#pragma once

#include <string>

namespace input {
    template<typename T>
    T getInput(const std::string& prompt);
}

#include "input.tpp"