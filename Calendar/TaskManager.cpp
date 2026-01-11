#include "TaskManager.h"
#include "Utils.h"
#include "DateLogic.h"

#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// проверка задач для сортировки
bool compareTasks(const Task& a, const Task& b) {
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    if (a.day != b.day) return a.day < b.day;
    if (a.hour != b.hour) return a.hour < b.hour;
    return a.minute < b.minute;
}

// сортировка задач уже таблице
void sortTasks(vector<Task>& tasks) {
    sort(tasks.begin(), tasks.end(), compareTasks);
}

// печать одна строчка задачи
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

// весь лист задач 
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
void inputDateTime(Task& t) {
    while (true) {
        t.year = getIntInput("Введите год", 2000, 2100);
        t.month = getIntInput("Введите месяц", 1, 12);
        int maxDays = getDaysInMonth(t.month, t.year);
        t.day = getIntInput("Введите день", 1, maxDays);
        if (isValidDate(t.day, t.month, t.year)) break;
        setColor(RED); cout << "Некорректная дата!\n"; setColor(WHITE);
    }
    t.hour = getIntInput("Введите часы", 0, 23);
    t.minute = getIntInput("Введите минуты", 0, 59);
} 

// функция для ввода даты/времени/текста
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

// проверка на дубликат
bool isDuplicate(const vector<Task>& tasks, const Task& newTask) {
    for (const auto& t : tasks) {
        if (t.year == newTask.year && t.month == newTask.month &&
            t.day == newTask.day && t.hour == newTask.hour &&
            t.minute == newTask.minute && t.text == newTask.text) {
            return true;
        }
    }
    return false;
}

// добавить задачу
void addTask(vector<Task>& tasks) {
    printHeader("Добавление новой задачи");
    Task t;
    inputDateTime(t);
    t.text = getStringInput("Введите описание задачи");

    if (isDuplicate(tasks, t)) {
        setColor(RED); cout << "[Ошибка] Такая задача уже существует!\n";
    }
    else {
        tasks.push_back(t);
        sortTasks(tasks);
        setColor(GREEN); cout << "[Успех] Задача добавлена!\n";
    }
}

// удалить задачи
void deleteTask(vector<Task>& tasks) {
    printHeader("Удаление задачи");
    listTasks(tasks);
    if (tasks.empty()) return;
    int index = getIntInput("Номер задачи для удаления (0 - отмена)", 0, tasks.size());
    if (index == 0) return;
    tasks.erase(tasks.begin() + index - 1);
    setColor(GREEN); cout << "[Успех] Задача удалена.\n";
}

// изменить задачу с проверкой на дубликат
void editTask(vector<Task>& tasks) {
    printHeader("Редактирование задачи");
    listTasks(tasks);
    if (tasks.empty()) return;

    int index = getIntInput("Номер задачи для правки (0 - отмена)", 0, (int)tasks.size());
    if (index == 0) return;

    // создаем временную копию для редактирования, чтобы проверить на дубликат
    Task editedTask = tasks[index - 1];

    cout << "\nЧто изменить?\n";
    cout << "1. Полностью всю задачу\n";
    cout << "2. Только текст\n";
    cout << "3. Только дату и время\n";
    cout << "0. Отмена\n";

    int choice = getIntInput("Выбор", 0, 3);

    if (choice == 1) {
        inputDateTime(editedTask);
        editedTask.text = getStringInput("Новый текст");
    }
    else if (choice == 2) {
        editedTask.text = getStringInput("Новый текст");
    }
    else if (choice == 3) {
        inputDateTime(editedTask); 
    }
    else {
        return;
    }

    if (isDuplicate(tasks, editedTask)) {
        setColor(RED); cout << "[Ошибка] Изменения не сохранены: такая задача уже есть в списке!\n";
    }
    else {
        tasks[index - 1] = editedTask;
        sortTasks(tasks);
        setColor(GREEN); cout << "[Успех] Задача обновлена!\n";
    }
}

// поиск задачи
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