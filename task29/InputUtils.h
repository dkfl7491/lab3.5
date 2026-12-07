// Вспомогательные функции безопасного ввода с клавиатуры
#pragma once
#include <iostream>
#include <string>

struct InputClosed {};

inline std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s)) throw InputClosed{};
    return s;
}

// Строка не должна быть пустой
inline std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string s = readLine(prompt);
        if (!s.empty()) return s;
        std::cout << "Значение не может быть пустым.\n";
    }
}

// Целое число в диапазоне [min, max]
inline int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::string s = readLine(prompt);
        try {
            size_t pos = 0;
            int v = std::stoi(s, &pos);
            if (pos == s.size() && v >= min && v <= max) return v;
        } catch (...) {
        }
        std::cout << "Введите целое число от " << min << " до " << max << ".\n";
    }
}
