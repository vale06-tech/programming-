// lab7.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <clocale>

using namespace std;

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Ошибка: введите число!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}

bool afterTask() {
    cout << "\nЗадача завершена.\n";
    cout << "1. Выполнить задачу еще раз\n";
    cout << "2. Вернуться в главное меню\n";
    int choice = readInt("Выберите действие: ");
    return choice == 1;
}


bool isValidDate(const string& s) {
    if (s.size() != 10) return false;
    if (s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)s[i])) return false;
    }
    int y = stoi(s.substr(0, 4));
    int m = stoi(s.substr(5, 2));
    int d = stoi(s.substr(8, 2));
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1 || d > 31) return false;
    return true;
}

string readDate(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (isValidDate(s)) return s;
        cout << "Неверная дата. Формат: ГГГГ-ММ-ДД (например, 2025-05-14).\n";
    }
}

// ==================== ЗАДАЧА 1. ДНЕВНИК НАСТРОЕНИЯ ====================

struct MoodEntry {
    string date;
    int score;
    string comment;
};

const string MOOD_FILE = "mood.csv";

vector<MoodEntry> loadMood() {
    vector<MoodEntry> entries;
    ifstream fin(MOOD_FILE);
    if (!fin) return entries;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string d, sc, c;
        if (!getline(iss, d, ',')) continue;
        if (!getline(iss, sc, ',')) continue;
        getline(iss, c);
        try {
            MoodEntry e;
            e.date = d;
            e.score = stoi(sc);
            e.comment = c;
            entries.push_back(e);
        }
        catch (...) {

        }
    }
    return entries;
}

void saveMood(const vector<MoodEntry>& entries) {
    ofstream fout(MOOD_FILE);
    if (!fout) throw runtime_error("Не удалось открыть mood.csv для записи");
    for (auto& e : entries) {
        fout << e.date << "," << e.score << "," << e.comment << "\n";
    }
}

void task1() {
    cout << "\n=== Задача 1. Дневник настроения ===\n";

    vector<MoodEntry> entries = loadMood();

    cout << "1. Добавить запись\n";
    cout << "2. Показать записи за день\n";
    cout << "3. Среднее настроение за период\n";
    cout << "0. Назад\n";
    int choice = readInt("Выберите: ");
    if (choice == 0) return;

    try {
        if (choice == 1) {
            MoodEntry e;
            e.date = readDate("Дата (ГГГГ-ММ-ДД): ");
            while (true) {
                e.score = readInt("Оценка (1-5): ");
                if (e.score >= 1 && e.score <= 5) break;
                cout << "Оценка должна быть от 1 до 5.\n";
            }
            e.comment = readLine("Комментарий (можно пусто): ");
            entries.push_back(e);
            saveMood(entries);
            cout << "Запись сохранена.\n";
        }
        else if (choice == 2) {
            string d = readLine("Введите дату (ГГГГ-ММ-ДД): ");
            bool found = false;
            for (auto& e : entries) {
                if (e.date == d) {
                    cout << e.date << " | " << e.score << " | " << e.comment << "\n";
                    found = true;
                }
            }
            if (!found) cout << "Записей за эту дату нет.\n";
        }
        else if (choice == 3) {
            string from = readLine("Начало периода (ГГГГ-ММ-ДД): ");
            string to = readLine("Конец периода (ГГГГ-ММ-ДД): ");
            int sum = 0, cnt = 0;
            for (auto& e : entries) {
                if (e.date >= from && e.date <= to) {
                    sum += e.score;
                    cnt++;
                }
            }
            if (cnt == 0) cout << "Записей за период нет.\n";
            else cout << "Среднее настроение: " << fixed << setprecision(2) << (double)sum / cnt << "\n";
        }
        else {
            cout << "Неверный пункт.\n";
        }
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

// ==================== ЗАДАЧА 2. УМНЫЙ СПИСОК ДЕЛ ====================

struct Task {
    string title;
    int priority;
    string deadline;
    bool done;
};

const string TODO_FILE = "todo.txt";

vector<Task> loadTasks() {
    vector<Task> tasks;
    ifstream fin(TODO_FILE);
    if (!fin) return tasks;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        Task t;
        string doneStr;

        if (!getline(iss, t.title, '|')) continue;
        if (!getline(iss, doneStr, '|')) continue;
        if (!getline(iss, t.deadline, '|')) continue;
        string d;
        getline(iss, d);
        try {
            t.priority = stoi(doneStr);
            t.done = (d == "1");
            tasks.push_back(t);
        }
        catch (...) {}
    }
    return tasks;
}

void saveTasks(const vector<Task>& tasks) {
    ofstream fout(TODO_FILE);
    if (!fout) throw runtime_error("Не удалось открыть todo.txt для записи");
    for (auto& t : tasks) {
        fout << t.title << "|" << t.priority << "|" << t.deadline << "|" << (t.done ? 1 : 0) << "\n";
    }
}

void task2() {
    cout << "\n=== Задача 2. Умный список дел ===\n";

    vector<Task> tasks = loadTasks();

    cout << "1. Добавить задачу\n";
    cout << "2. Показать все\n";
    cout << "3. Отметить выполненной/снять отметку\n";
    cout << "4. Удалить задачу\n";
    cout << "5. Задачи на сегодня и просроченные\n";
    cout << "0. Назад\n";
    int choice = readInt("Выберите: ");
    if (choice == 0) return;

    try {
        if (choice == 1) {
            Task t;
            t.title = readLine("Название: ");
            t.priority = readInt("Приоритет (1-5): ");
            t.deadline = readDate("Срок (ГГГГ-ММ-ДД): ");
            t.done = false;
            tasks.push_back(t);
            saveTasks(tasks);
            cout << "Задача добавлена.\n";
        }
        else if (choice == 2) {
            if (tasks.empty()) cout << "Список пуст.\n";
            for (size_t i = 0; i < tasks.size(); ++i) {
                cout << i << ". [" << (tasks[i].done ? "x" : " ") << "] "
                    << tasks[i].title << " | приоритет " << tasks[i].priority
                    << " | срок " << tasks[i].deadline << "\n";
            }
        }
        else if (choice == 3) {
            int idx = readInt("Индекс задачи: ");
            if (idx < 0 || idx >= (int)tasks.size()) throw out_of_range("Неверный индекс");
            tasks[idx].done = !tasks[idx].done;
            saveTasks(tasks);
            cout << "Отметка изменена.\n";
        }
        else if (choice == 4) {
            int idx = readInt("Индекс для удаления: ");
            if (idx < 0 || idx >= (int)tasks.size()) throw out_of_range("Неверный индекс");
            tasks.erase(tasks.begin() + idx);
            saveTasks(tasks);
            cout << "Удалено.\n";
        }
        else if (choice == 5) {
            string today = readLine("Введите сегодняшнюю дату (ГГГГ-ММ-ДД): ");
            bool found = false;
            for (auto& t : tasks) {
                if (t.deadline == today || t.deadline < today) {
                    cout << "[" << (t.done ? "x" : " ") << "] " << t.title
                        << " | срок " << t.deadline
                        << (t.deadline < today ? " (просрочено)" : " (сегодня)") << "\n";
                    found = true;
                }
            }
            if (!found) cout << "Таких задач нет.\n";
        }
        else {
            cout << "Неверный пункт.\n";
        }
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

// ==================== ЗАДАЧА 3. ИНВЕНТАРЬ ГЕЙМЕРА ====================

struct Item {
    string name;
    int count;
    string type; // "оружие", "зелье", "броня"
};

const string INVENTORY_FILE = "inventory.bin";


void writeString(ofstream& fout, const string& s) {
    size_t len = s.size();
    fout.write((const char*)&len, sizeof(len));
    fout.write(s.data(), len);
}

string readString(ifstream& fin) {
    size_t len = 0;
    fin.read((char*)&len, sizeof(len));
    if (!fin) return "";
    string s(len, '\0');
    fin.read(&s[0], len);
    return s;
}

vector<Item> loadInventory() {
    vector<Item> items;
    ifstream fin(INVENTORY_FILE, ios::binary);
    if (!fin) return items;

    while (true) {
        Item it;
        it.name = readString(fin);
        if (!fin) break;
        fin.read((char*)&it.count, sizeof(it.count));
        it.type = readString(fin);
        if (!fin) break;
        items.push_back(it);
    }
    return items;
}

void saveInventory(const vector<Item>& items) {
    ofstream fout(INVENTORY_FILE, ios::binary);
    if (!fout) throw runtime_error("Не удалось открыть inventory.bin для записи");
    for (auto& it : items) {
        writeString(fout, it.name);
        fout.write((const char*)&it.count, sizeof(it.count));
        writeString(fout, it.type);
    }
}

void task3() {
    cout << "\n=== Задача 3. Инвентарь геймера ===\n";

    vector<Item> items = loadInventory();

    cout << "1. Добавить предмет\n";
    cout << "2. Показать весь инвентарь\n";
    cout << "3. Показать предметы указанного типа\n";
    cout << "4. Сортировать по количеству (убывание)\n";
    cout << "0. Назад\n";
    int choice = readInt("Выберите: ");
    if (choice == 0) return;

    try {
        if (choice == 1) {
            Item it;
            it.name = readLine("Название: ");
            it.count = readInt("Количество: ");
            it.type = readLine("Тип (оружие/зелье/броня): ");
            items.push_back(it);
            saveInventory(items);
            cout << "Предмет добавлен.\n";
        }
        else if (choice == 2) {
            if (items.empty()) cout << "Инвентарь пуст.\n";
            for (auto& it : items) {
                cout << it.name << " | " << it.count << " | " << it.type << "\n";
            }
        }
        else if (choice == 3) {
            string type = readLine("Тип: ");
            int total = 0;
            for (auto& it : items) {
                if (it.type == type) {
                    cout << it.name << " | " << it.count << "\n";
                    total += it.count;
                }
            }
            cout << "Общее количество типа \"" << type << "\": " << total << "\n";
        }
        else if (choice == 4) {
            sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
                return a.count > b.count;
                });
            saveInventory(items);
            cout << "Отсортировано и сохранено.\n";
        }
        else {
            cout << "Неверный пункт.\n";
        }
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

// ==================== ГЛАВНОЕ МЕНЮ ====================

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    while (true) {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 7 ===\n";
        cout << "Задача 1. Дневник настроения\n";
        cout << "Задача 2. Умный список дел\n";
        cout << "Задача 3. Инвентарь геймера\n";
        cout << "0. Выход\n";

        int choice = readInt("Выберите задачу: ");
        if (choice == 0) break;

        try {
            if (choice == 1) {
                do { task1(); } while (afterTask());
            }
            else if (choice == 2) {
                do { task2(); } while (afterTask());
            }
            else if (choice == 3) {
                do { task3(); } while (afterTask());
            }
            else {
                cout << "Неверный пункт меню.\n";
            }
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }

    cout << "Выход из программы.\n";
    return 0;
}
