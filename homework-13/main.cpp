#include "Vector.hpp"

// Одна и та же демонстрация для всех четырёх типов.
template <typename T>
bool Demo(const char* type) {
    Vector<T> a, b;
    std::cout << "\n" << type << " — введите два вектора (четыре значения):\n";
    if (!(std::cin >> a >> b)) {
        std::cerr << "Ошибка ввода.\n";
        return false;
    }

    std::cout << "a = " << a << ", b = " << b
              << "\na + b = " << (a + b)
              << "\na - b = " << (a - b)
              << "\na * b = " << (a * b) << '\n';
    return true;
}

int main() {
    if (!Demo<int>("int") || !Demo<double>("double") ||
        !Demo<char>("char") || !Demo<std::string>("string")) {
        return 1;
    }
}
