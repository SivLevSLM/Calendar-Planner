#pragma once
#include <string>

// основная структура
struct Task {
    int day, month, year;
    int hour, minute;
    std::string text;
};