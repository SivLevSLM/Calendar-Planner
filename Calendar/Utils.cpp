#define NOMINMAX
#include "Utils.h"
#include <iostream>
#include <windows.h>
#include <limits>

using namespace std;

void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void clearScreen() {
    system("cls");
}

void printHeader(string title) {
    setColor(YELLOW);
    cout << "\n=== " << title << " ===\n";
    setColor(WHITE);
}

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