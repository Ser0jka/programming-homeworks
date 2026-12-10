#include <iostream>
#include <queue>
#include <stack>
#include <string>

bool IsPalindrome(const std::string& text) {
    std::stack<std::string> backward;
    std::queue<std::string> forward;

    for (std::size_t start = 0; start < text.size();) {
        std::size_t end = start + 1;
        // Байты продолжения UTF-8 входят в тот же символ.
        while (end < text.size() && (text[end] & 0xC0) == 0x80) {
            ++end;
        }
        std::string symbol = text.substr(start, end - start);
        backward.push(symbol);
        forward.push(symbol);
        start = end;
    }

    while (!forward.empty()) {
        // Очередь выдаёт символы слева направо, стек — справа налево.
        if (forward.front() != backward.top()) {
            return false;
        }
        forward.pop();
        backward.pop();
    }
    return true;
}

int main() {
    std::cout << "Введите строку для проверки на палиндром: ";
    std::string text;
    if (!std::getline(std::cin, text)) {
        return 1;
    }
    std::cout << (IsPalindrome(text) ? "Это палиндром." : "Это не палиндром.")
              << '\n';
}
