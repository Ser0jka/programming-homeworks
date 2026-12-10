#include "VectorTasks.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>

static bool IsEven(int number) {
    return number % 2 == 0;
}

bool ReadNumbers(std::vector<int>& numbers) {
    std::ifstream file("numbers.txt");
    if (!file) {
        std::cerr << "Не удалось открыть numbers.txt.\n";
        return false;
    }

    while (file >> std::ws && !file.eof()) {
        int number;
        if (!(file >> number)) {
            std::cerr << "В файле должны быть целые числа.\n";
            return false;
        }
        numbers.push_back(number);
    }
    if (numbers.empty()) {
        std::cerr << "В файле нет чисел.\n";
        return false;
    }
    return true;
}

void ShowOccurrences(const std::vector<int>& numbers, int n) {
    // После каждого совпадения продолжаем поиск со следующей позиции.
    auto occurrences = std::count(numbers.begin(), numbers.end(), n);
    std::cout << "Число " << n << " встречается: " << occurrences << '\n';
    std::cout << "Позиции числа " << n << ':';
    for (auto it = std::find(numbers.begin(), numbers.end(), n);
         it != numbers.end(); it = std::find(it + 1, numbers.end(), n)) {
        std::cout << ' ' << (it - numbers.begin() + 1);
    }
    if (occurrences == 0) {
        std::cout << " нет";
    }
    std::cout << '\n';
}

void ShowEvenAndSum(const std::vector<int>& numbers) {
    auto evenCount = std::count_if(numbers.begin(), numbers.end(), IsEven);
    auto oddCount = numbers.end() - numbers.begin() - evenCount;
    std::cout << "Количество чётных: " << evenCount << "\nПозиции чётных:";
    for (auto it = std::find_if(numbers.begin(), numbers.end(), IsEven);
         it != numbers.end(); it = std::find_if(it + 1, numbers.end(), IsEven)) {
        std::cout << ' ' << (it - numbers.begin() + 1);
    }
    if (evenCount == 0) {
        std::cout << " нет";
    }
    std::cout << '\n';

    bool onlyEven = evenCount > oddCount;
    long long sum = 0;
    for (int number : numbers) {
        if (!onlyEven || IsEven(number)) {
            sum += number;
        }
    }
    std::cout << (onlyEven ? "Сумма чётных: " : "Сумма всех: ") << sum << '\n';
}

void PrintVector(const char* label, const std::vector<int>& numbers) {
    std::cout << label;
    for (int number : numbers) {
        std::cout << ' ' << number;
    }
    std::cout << '\n';
}
