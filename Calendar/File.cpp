#include "File.h"
#include "Utils.h"
#include "DateLogic.h"
#include "TaskManager.h"

#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

// сохраненеие задач в файл txt 
void saveTasks(const vector<Task>& tasks, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        setColor(RED);
        cout << "[Ошибка] Не удалось записать файл " << filename << "!\n";
        return;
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
    cout << "[Файл] Данные сохранены в '" << filename << "'.\n";
}


// импорт задач из файла txt c проверкой на дубликаты
void loadTasks(vector<Task>& tasks, const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        setColor(YELLOW);
        cout << "[Файл] Файл '" << filename << "' не найден.\n";
        return;
    }

    Task t;
    char dot1, dot2, colon;
    int loadedCount = 0;
    int errorCount = 0;
    int duplicateCount = 0;

    // 10.09.2001 12:45 Текст
    while (file >> t.day >> dot1 >> t.month >> dot2 >> t.year >> t.hour >> colon >> t.minute) {
        char space;
        file.get(space);
        getline(file, t.text);
        if (!t.text.empty() && t.text[0] == ' ') t.text.erase(0, 1);

        bool isDateOk = isValidDate(t.day, t.month, t.year);
        bool isTimeOk = (t.hour >= 0 && t.hour <= 23) && (t.minute >= 0 && t.minute <= 59);

        if (isDateOk && isTimeOk) {
            if (!isDuplicate(tasks, t)) {
                tasks.push_back(t);
                loadedCount++;
            }
            else {
                duplicateCount++;
            }
        }
        else {
            errorCount++;
        }
    }
    file.close();

    setColor(GREEN);
    cout << "[Файл] Загружено: " << loadedCount << " новых задач из '" << filename << "'.\n";

    if (duplicateCount > 0) {
        setColor(YELLOW);
        cout << "[Инфо] Пропущено дубликатов: " << duplicateCount << ".\n";
    }
    if (errorCount > 0) {
        setColor(RED);
        cout << "[Внимание] Пропущено строк с ошибками форматирования: " << errorCount << ".\n";
    }
}