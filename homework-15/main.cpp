#include "VectorTasks.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

int main() {
    std::vector<int> numbers;
    if (!ReadNumbers(numbers)) {
        return 1;
    }

    int n;
    std::cout << "Введите n: " << std::flush;
    if (!(std::cin >> n)) {
        std::cerr << "Введите целое число.\n";
        return 1;
    }

    ShowOccurrences(numbers, n);
    ShowEvenAndSum(numbers);

    PrintVector("Исходный вектор:", numbers);
    std::sort(numbers.begin(), numbers.end());
    PrintVector("Отсортированный вектор:", numbers);

    std::swap(numbers.front(), numbers.back());
    PrintVector("После обмена:", numbers);
}
