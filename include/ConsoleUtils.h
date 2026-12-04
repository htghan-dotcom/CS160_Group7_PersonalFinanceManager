#pragma once
#include <iostream>
#include <cstdlib>
#include <string>

#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
#endif
namespace ConsoleUtils {

    constexpr const char* RESET   = "\033[0m";
    constexpr const char* BOLD    = "\033[1m";
    constexpr const char* DIM     = "\033[2m";
    constexpr const char* RED     = "\033[31m";
    constexpr const char* GREEN   = "\033[32m";
    constexpr const char* YELLOW  = "\033[33m";
    constexpr const char* CYAN    = "\033[36m";

    inline void initConsole() {
        #ifdef _WIN32
            SetConsoleOutputCP(CP_UTF8);
            SetConsoleCP(CP_UTF8);
            HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
            if (hOut != INVALID_HANDLE_VALUE) {
                DWORD dwMode = 0;
                if (GetConsoleMode(hOut, &dwMode)) {
                    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
                }
            }
        #endif
    }

    inline void clearScreen() {
        #ifdef _WIN32
            std::system("cls");
        #else
            std::system("clear");
        #endif
    }

    inline void pauseScreen() {
        std::cout << DIM << "\nPress Enter to continue..." << RESET;
        std::string dummy;
        std::getline(std::cin, dummy);
    }

    inline int getValidChoice() {
        int choice;
        while (!(std::cin >> choice)) {
            std::cin.clear();             
            std::cin.ignore(10000, '\n'); 
            std::cout << "Invalid input! Please enter a number: ";
        }
        return choice;
    }

    inline std::string formatMoney(long long amount) {
        bool neg = amount < 0;
        unsigned long long absVal = neg ? -static_cast<unsigned long long>(amount)
                                        : static_cast<unsigned long long>(amount);
        std::string s = std::to_string(absVal);
        for (int i = static_cast<int>(s.length()) - 3; i > 0; i -= 3) {
            s.insert(i, ",");
        }
        return (neg ? "-" : "") + s + " VND";
    }

    inline size_t utf8Length(const std::string& s) {
        size_t len = 0;
        for (unsigned char c : s) {
            if ((c & 0xC0) != 0x80) {
                ++len;
            }
        }
        return len;
    }

    inline std::string fitText(const std::string& s, size_t width, bool alignRight = false) {
        size_t vlen = utf8Length(s);
        if (vlen <= width) {
            std::string pad(width - vlen, ' ');
            return alignRight ? (pad + s) : (s + pad);
        }
        if (width <= 3) {
            return std::string(width, '.');
        }

        std::string out;
        size_t count = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(s[i]);
            if ((c & 0xC0) != 0x80) {
                if (count == width - 3) break;
                ++count;
            }
            out += s[i];
        }
        return out + "...";
    }

    inline void printBar(long long part, long long whole, int width, const char* color) {
        double ratio = (whole > 0 && part > 0) ? static_cast<double>(part) / whole : 0.0;
        if (ratio > 1.0) ratio = 1.0;
        int filled = static_cast<int>(ratio * width + 0.5);

        std::cout << color;
        for (int i = 0; i < filled; ++i) std::cout << "█";
        std::cout << DIM;
        for (int i = filled; i < width; ++i) std::cout << "░";
        std::cout << RESET;
    }
}