#include "TaskManager.h"
#include "Utils.h"
#include "DateLogic.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

bool compareTasks(const Task& a, const Task& b) {
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    if (a.day != b.day) return a.day < b.day;
    if (a.hour != b.hour) return a.hour < b.hour;
    return a.minute < b.minute;
}

void sortTasks(vector<Task>& tasks) {
    sort(tasks.begin(), tasks.end(), compareTasks);
}

void printTaskSingle(int index, const Task& t) {
    cout << "#" << index + 1 << " | ";
    setColor(LIGHTCYAN);
    cout << getDayName(t.day, t.month, t.year) << " ";
    setColor(WHITE);

    cout << setfill('0') << setw(2) << t.day << "." << setw(2) << t.month << "." << t.year << " ";
    cout << setw(2) << t.hour << ":" << setw(2) << t.minute << " | ";
    cout << t.text << "\n";
    cout << setfill(' ');
}

void listTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        setColor(DARKGREY); cout << "Список задач пуст.\n"; setColor(WHITE); return;
    }
    setColor(LIGHTMAGENTA);
    cout << "--------------------------------------------------------\n";
    cout << "ID | Дн Дата       Время | Задача\n";
    cout << "--------------------------------------------------------\n";
    setColor(WHITE);
    for (size_t i = 0; i < tasks.size(); ++i) printTaskSingle(i, tasks[i]);
    cout << "--------------------------------------------------------\n";
}

// функция для ввода даты/времени
void inputTaskData(Task& t) {
    while (true) {
        t.year = getIntInput("Введите год", 2000, 2100);
        t.month = getIntInput("Введите месяц", 1, 12);
        int maxDays = getDaysInMonth(t.month, t.year);
        t.day = getIntInput("Введите день", 1, maxDays);
        if (isValidDate(t.day, t.month, t.year)) break;
        cout << "Некорректная дата!\n";
    }
    t.hour = getIntInput("Введите часы", 0, 23);
    t.minute = getIntInput("Введите минуты", 0, 59);
    t.text = getStringInput("Введите описание задачи");
}

void addTask(vector<Task>& tasks) {
    printHeader("Добавление новой задачи");
    Task t;
    inputTaskData(t);
    tasks.push_back(t);
    sortTasks(tasks);
    setColor(GREEN); cout << "[Успех] Задача добавлена!\n";
}

void deleteTask(vector<Task>& tasks) {
    printHeader("Удаление задачи");
    listTasks(tasks);
    if (tasks.empty()) return;
    int index = getIntInput("Номер задачи для удаления (0 - отмена)", 0, tasks.size());
    if (index == 0) return;
    tasks.erase(tasks.begin() + index - 1);
    setColor(GREEN); cout << "[Успех] Задача удалена.\n";
}

void editTask(vector<Task>& tasks) {
    printHeader("Редактирование задачи");
    listTasks(tasks);
    if (tasks.empty()) return;

    int index = getIntInput("Номер задачи для правки (0 - отмена)", 0, tasks.size());
    if (index == 0) return;

    Task& t = tasks[index - 1]; 

    cout << "\nТекущая задача:\n";
    printTaskSingle(index - 1, t);

    cout << "\nЧто изменить?\n";
    cout << "1. Полностью всю задачу\n";
    cout << "2. Только текст\n";
    cout << "3. Только дату и время\n";
    cout << "0. Отмена\n";

    int choice = getIntInput("Выбор", 0, 3);

    if (choice == 1) {
        inputTaskData(t);
    }
    else if (choice == 2) {
        t.text = getStringInput("Новый текст");
    }
    else if (choice == 3) {
        string oldText = t.text;
        inputTaskData(t);
        t.text = oldText;
    }
    else {
        return;
    }

    sortTasks(tasks);
    setColor(GREEN); cout << "[Успех] Задача обновлена!\n";
}

void searchTasks(const vector<Task>& tasks) {
    printHeader("Поиск задач по дате");
    int sYear = getIntInput("Год", 2000, 2100);
    int sMonth = getIntInput("Месяц", 1, 12);
    int sDay = getIntInput("День", 1, 31);

    bool found = false;
    cout << "\nРезультаты:\n";
    for (size_t i = 0; i < tasks.size(); ++i) {
        if (tasks[i].year == sYear && tasks[i].month == sMonth && tasks[i].day == sDay) {
            printTaskSingle(i, tasks[i]);
            found = true;
        }
    }
    if (!found) { setColor(YELLOW); cout << "Ничего не найдено.\n"; }
}