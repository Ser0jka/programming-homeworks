#include <iostream>
#include <stack>
#include <string>

bool IsBalanced(const std::string& text) {
    std::stack<char> opened;

    for (char symbol : text) {
        if (symbol == '(' || symbol == '{') {
            opened.push(symbol);
        } else if (symbol == ')' || symbol == '}') {
            // Закрывающая скобка должна совпадать с последней открытой.
            char expected = (symbol == ')') ? '(' : '{';
            if (opened.empty() || opened.top() != expected) {
                return false;
            }
            opened.pop();
        }
    }
    return opened.empty();
}

int main() {
    std::cout << "Введите строку со скобками: ";
    std::string text;
    if (!std::getline(std::cin, text)) {
        return 1;
    }
    std::cout << (IsBalanced(text) ? "Скобки сбалансированы."
                                  : "Скобки не сбалансированы.")
              << '\n';
}
