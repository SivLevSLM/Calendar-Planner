#pragma once
#include <string>

// цвета
enum ConsoleColor {
    BLUE = 1, GREEN = 2, CYAN = 3, RED = 4, MAGENTA = 5, BROWN = 6, LIGHTGREY = 7,
    DARKGREY = 8, LIGHTBLUE = 9, LIGHTGREEN = 10, LIGHTCYAN = 11, LIGHTRED = 12,
    LIGHTMAGENTA = 13, YELLOW = 14, WHITE = 15
};

void setColor(int color);
void clearScreen();
void printHeader(std::string title);
int getIntInput(std::string prompt, int min, int max);
std::string getStringInput(std::string prompt);