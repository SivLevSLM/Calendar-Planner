#pragma once
#include <string>

bool isLeapYear(int year);
int getDaysInMonth(int month, int year);
int getDayOfWeek(int d, int m, int y);
std::string getDayName(int d, int m, int y);
bool isValidDate(int d, int m, int y);
void printCalendar(int month, int year);