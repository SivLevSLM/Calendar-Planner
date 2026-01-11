#define NOMINMAX
#include "Utils.h"
#include <iostream>
#include <windows.h>
#include <limits>

using namespace std;

// чтоб сократить ввод, функция для изменения цвета
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

// просто для красоты очистка командной строки под другим названием, более красивым
void clearScreen() {
    system("cls");
}

// заголовок на некоторые функции
void printHeader(string title) {
    setColor(YELLOW);
    cout << "\n=== " << title << " ===\n";
    setColor(WHITE);
}

// проверка ввода на избежания ошибок 
int getIntInput(string prompt, int min, int max) {
    int value;
    while (true) {
        setColor(LIGHTCYAN);
        cout << prompt << " (" << min << " - " << max << "): ";
        setColor(WHITE);

        if (cin >> value) {
            if (value >= min && value <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            else {
                setColor(RED);
                cout << "[Ошибка] Число вне диапазона!\n";
            }
        }
        else {
            setColor(RED);
            cout << "[Ошибка] Введите число!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// тоже проверка ввода на избежания ошибок
string getStringInput(string prompt) {
    string line;
    while (true) {
        setColor(LIGHTCYAN);
        cout << prompt << ": ";
        setColor(WHITE);
        getline(cin, line);
        if (!line.empty()) return line;
        setColor(RED);
        cout << "[Ошибка] Текст не может быть пустым!\n";
    }
}