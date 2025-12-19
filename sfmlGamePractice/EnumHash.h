#pragma once

struct enumClassHash {
    template <typename T>
    std::size_t operator()(T t) const {
        return std::hash<std::underlying_type_t<T>>{}(static_cast<std::underlying_type_t<T>>(t));
    }
};