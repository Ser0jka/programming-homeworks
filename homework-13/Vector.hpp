#pragma once
#include <iostream>
#include <string>

// Двумерный вектор. T задаёт тип каждой координаты.
template <typename T>
struct Vector {
    T x{};
    T y{};

    auto operator+(const Vector& other) const {
        return Vector<decltype(x + other.x)>{x + other.x, y + other.y};
    }

    auto operator-(const Vector& other) const {
        return Vector<decltype(x - other.x)>{x - other.x, y - other.y};
    }

    auto operator*(const Vector& other) const {
        return x * other.x + y * other.y;
    }
};

template <typename T>
std::istream& operator>>(std::istream& in, Vector<T>& v) {
    return in >> v.x >> v.y;
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const Vector<T>& v) {
    return out << '(' << v.x << ", " << v.y << ')';
}

template <>
inline auto Vector<std::string>::operator+(const Vector& other) const {
    return Vector<std::string>{x + other.x, y + other.y};
}

inline std::string RemoveFirst(std::string text, const std::string& part) {
    auto position = text.find(part);
    if (position != std::string::npos) {
        text.erase(position, part.size());
    }
    return text;
}

template <>
inline auto Vector<std::string>::operator-(const Vector& other) const {
    return Vector<std::string>{RemoveFirst(x, other.x), RemoveFirst(y, other.y)};
}

template <>
inline auto Vector<std::string>::operator*(const Vector& other) const {
    // Каждое совпадение координат даёт один балл.
    return (x == other.x) + (y == other.y);
}
