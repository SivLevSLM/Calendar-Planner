#include "DateLogic.h"
#include "Utils.h"

#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

// проверка високосного года
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// выборка дней на месяц по их номеру и с учётом високосного года
int getDaysInMonth(int month, int year) {
    int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month];
}

// алгоритм Сакамото позволяет определить день недели 
// если январь или февраль считаем как часть прошлого года чтобы совпасть по дням недели
int getDayOfWeek(int d, int m, int y) {
    static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    y -= m < 3;
    // формула считает день недели
    return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}

//функция просто с названиями дней недели работает с верхней 
string getDayName(int d, int m, int y) {
    string days[] = { "Вс", "Пн", "Вт", "Ср", "Чт", "Пт", "Сб" };
    return days[getDayOfWeek(d, m, y)];
}

// проверка ввода
bool isValidDate(int d, int m, int y) {
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1 || d > getDaysInMonth(m, y)) return false;
    return true;
}

// функция печатает календарь на месяц
void printCalendar(int month, int year) {
    string months[] = { "", "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь",
                        "Июль", "Август", "Сентябрь", "Октябрь", "Ноябрь", "Декабрь" };
    printHeader("Календарь: " + months[month] + " " + to_string(year));

    setColor(LIGHTGREEN);
    cout << " Пн Вт Ср Чт Пт Сб Вс\n";
    setColor(WHITE);
    int daysInMonth = getDaysInMonth(month, year);
    int standardWeekDay = getDayOfWeek(1, month, year);
    int shift = (standardWeekDay == 0) ? 6 : standardWeekDay - 1;

    for (int i = 0; i < shift; i++) cout << "   ";
    int currentDayOfWeek = shift;

    for (int day = 1; day <= daysInMonth; day++) {
        printf("%3d", day);
        currentDayOfWeek++;
        if (currentDayOfWeek > 6) {
            currentDayOfWeek = 0;
            cout << "\n";
        }
    }
    cout << "\n";
}