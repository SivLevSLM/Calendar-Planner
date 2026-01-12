#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <vector>
#include <fstream>

#include "TaskStruct.h"
#include "Utils.h"
#include "DateLogic.h"
#include "File.h"
#include "TaskManager.h"

using namespace std;

// создаём 2 переменные файлов для работы с ними
const string MAIN_FILE = "tasks.txt";
const string IMPORT_FILE = "taskim.txt";

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // создание файла в подходящем формате
    {
        ifstream checkFile(IMPORT_FILE);
        if (!checkFile.is_open()) {
            ofstream createFile(IMPORT_FILE);
            createFile << "01.01.2025 09:00 Пример задачи (Формат: ДД.ММ.ГГГГ ЧЧ:ММ Текст)\n";
            createFile.close();
            setColor(GREEN);
            cout << "[Инфо] Файл '" << IMPORT_FILE << "' не найден. Создан новый с примерами.\n";
            setColor(WHITE);
        }
        else {
            checkFile.close();
        }
    }

    vector<Task> tasks;
    loadTasks(tasks, MAIN_FILE);
    sortTasks(tasks);

    int choice;
    do {
        cout << "\n";
        setColor(LIGHTBLUE);
        cout << "?????????????????????????????????????\n";
        cout << "?         ПЛАНИРОВЩИК ЗАДАЧ         ?\n";
        cout << "?????????????????????????????????????\n";
        cout << "? 1. Список задач                   ?\n";
        cout << "? 2. Добавить задачу                ?\n";
        cout << "? 3. Редактировать задачу           ?\n";
        cout << "? 4. Удалить задачу                 ?\n";
        cout << "? 5. Поиск по дате                  ?\n";
        cout << "? 6. Календарь на месяц             ?\n";
        cout << "? 7. Сохранить в файл(tasks.txt)    ?\n";
        cout << "? 8. Загрузить из файла(taskim.txt) ?\n";
        cout << "? 0. Выход                          ?\n";
        cout << "?????????????????????????????????????\n";
        setColor(WHITE);

        choice = getIntInput("Ваш выбор", 0, 8);

        switch (choice) {
        case 1:
            clearScreen();
            printHeader("Ваши задачи");
            listTasks(tasks);
            break;
        case 2:
            addTask(tasks);
            break;
        case 3:
            clearScreen();
            editTask(tasks);
            break;
        case 4:
            clearScreen();
            deleteTask(tasks);
            break;
        case 5:
            clearScreen();
            searchTasks(tasks);
            break;
        case 6:
            clearScreen();
            {
                int m = getIntInput("Введите месяц", 1, 12);
                int y = getIntInput("Введите год", 2000, 2100);
                printCalendar(m, y);
            }
            break;
        case 7:
            saveTasks(tasks, MAIN_FILE);
            break;
        case 8:
            loadTasks(tasks, IMPORT_FILE);
            sortTasks(tasks);
            break;
        case 0:
            // автосохранение
            saveTasks(tasks, MAIN_FILE);
            cout << "До свидания!\n";
            break;
        }

    } while (choice != 0);

    return 0;
}