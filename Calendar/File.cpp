#include "File.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

const string LOAD_FILENAME = "taskim.txt";     
const string SAVE_FILENAME = "tasks.txt";

void saveTasks(const vector<Task>& tasks) {
    ofstream file(SAVE_FILENAME);
    if (!file.is_open()) {
        setColor(RED); cout << "[Ошибка] Не удалось создать файл " << SAVE_FILENAME << "!\n"; return;
    }

    for (const auto& t : tasks) {
        file << setfill('0') << setw(2) << t.day << "."
            << setw(2) << t.month << "."
            << t.year << " "
            << setw(2) << t.hour << ":"
            << setw(2) << t.minute << " "
            << t.text << "\n";
    }
    file.close();
    setColor(GREEN);
    cout << "[Файл] Данные успешно сохранены в '" << SAVE_FILENAME << "'.\n";
}

void loadTasks(vector<Task>& tasks) {
    ifstream file(LOAD_FILENAME);

    if (!file.is_open()) {
        setColor(YELLOW);
        cout << "[Файл] Файл '" << LOAD_FILENAME << "' не найден. Список пуст.\n";
        return;
    }

    tasks.clear();
    Task t;
    char dot1, dot2, colon;

    // формат: 10.09.2001 12:45 Текст
    while (file >> t.day >> dot1 >> t.month >> dot2 >> t.year >> t.hour >> colon >> t.minute) {
        char space;
        file.get(space);
        getline(file, t.text);
        // защита от краша
        if (!t.text.empty() && t.text[0] == ' ')
            t.text.erase(0, 1);

        tasks.push_back(t);
    }
    file.close();
    setColor(GREEN);
    cout << "[Файл] Загружено " << tasks.size() << " задач из '" << LOAD_FILENAME << "'.\n";
}