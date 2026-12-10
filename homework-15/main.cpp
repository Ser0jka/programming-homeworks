#include <algorithm>
#include <fstream>
#include <iostream>
#include <utility>
#include <vector>

bool IsEven(int number) {
    return number % 2 == 0;
}

void Print(const char* label, const std::vector<int>& numbers) {
    std::cout << label;
    for (int number : numbers) {
        std::cout << ' ' << number;
    }
    std::cout << '\n';
}

int main() {
    std::ifstream file("numbers.txt");
    if (!file) {
        std::cerr << "Не удалось открыть numbers.txt.\n";
        return 1;
    }

    std::vector<int> numbers;
    while (file >> std::ws && !file.eof()) {
        int number;
        if (!(file >> number)) {
            std::cerr << "В файле должны быть целые числа.\n";
            return 1;
        }
        numbers.push_back(number);
    }
    if (numbers.empty()) {
        std::cerr << "В файле нет чисел.\n";
        return 1;
    }

    int n;
    std::cout << "Введите n: " << std::flush;
    if (!(std::cin >> n)) {
        std::cerr << "Введите целое число.\n";
        return 1;
    }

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

    Print("Исходный вектор:", numbers);
    std::sort(numbers.begin(), numbers.end());
    Print("Отсортированный вектор:", numbers);
    std::swap(numbers.front(), numbers.back());
    Print("После обмена:", numbers);
}
