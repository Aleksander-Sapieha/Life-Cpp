namespace ptr {
    template<typename T>
    T* create(T& value) {
        return &value;
    }

    template<typename T>
    T& get(T* pointer) {
        return *pointer;
    }

    template<typename T>
    bool valid(T* pointer) {
        return pointer != nullptr;
    }

    template<typename T>
    bool empty(T* pointer) {
        return valid(pointer) && get(pointer) == T{};
    }
}