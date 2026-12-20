#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

inline std::string field(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, s)) throw std::runtime_error("Input closed");
        if (s.find_first_not_of(" \t") != std::string::npos) return s;
        std::cout << "Empty field. Try again." << std::endl;
    }
}

template<typename T>
T number(const std::string& prompt, T low, T high) {
    while (true) {
        std::istringstream line(field(prompt));
        T value;
        char extra;
        if (line >> value && !(line >> extra) && value >= low && value <= high)
            return value;
        std::cout << "Enter a number from " << low << " to " << high << std::endl;
    }
}
