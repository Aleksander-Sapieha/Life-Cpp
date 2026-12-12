#pragma once

namespace ptr {
    template<typename T>
    T* create(T& value);

    template<typename T>
    T& get(T* pointer);

    template<typename T>
    bool valid(T* pointer);

    template<typename T>
    bool empty(T* pointer);
}

// Template implementation
#include "ptr.tpp"
