// lab6.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cctype>
#include <limits>
#include <iomanip>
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

double readDouble(const string& prompt) {
    double value;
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
    return s;
}

// Возвращает true, если нужно выполнить задачу ещё раз
bool afterTask() {
    cout << "\nЗадача завершена.\n";
    cout << "1. Выполнить задачу еще раз\n";
    cout << "2. Вернуться в главное меню\n";
    int choice = readInt("Выберите действие: ");
    return choice == 1;
}

// ==================== ЗАДАЧА 1 ====================

void task1() {
    cout << "\n=== Задача 1. Умный анализатор успеваемости ===\n";

    int nSubjects = readInt("Введите количество предметов: ");
    int nStudents = readInt("Введите количество студентов: ");

    if (nSubjects <= 0 || nStudents <= 0) {
        cout << "Количество должно быть положительным.\n";
        return;
    }

    vector<string> subjects(nSubjects);
    for (int i = 0; i < nSubjects; ++i) {
        subjects[i] = readLine("Название предмета " + to_string(i + 1) + ": ");
    }

    vector<vector<int>> grades(nStudents, vector<int>(nSubjects));

    for (int s = 0; s < nStudents; ++s) {
        cout << "Оценки студента " << (s + 1) << ":\n";
        for (int p = 0; p < nSubjects; ++p) {
            while (true) {
                int g = readInt("  " + subjects[p] + ": ");
                if (g >= 2 && g <= 5) {
                    grades[s][p] = g;
                    break;
                }
                cout << "  Оценка должна быть от 2 до 5.\n";
            }
        }
    }

    cout << "\nСредний балл по предметам:\n";
    map<string, double> avgBySubject;
    for (int p = 0; p < nSubjects; ++p) {
        double sum = 0;
        for (int s = 0; s < nStudents; ++s) sum += grades[s][p];
        double avg = sum / nStudents;
        avgBySubject[subjects[p]] = avg;
        cout << "  " << subjects[p] << ": " << fixed << setprecision(2) << avg << "\n";
    }

    cout << "\nПроблемные предметы (средний балл < 3.5):\n";
    bool found = false;
    for (auto& kv : avgBySubject) {
        if (kv.second < 3.5) {
            cout << "  " << kv.first << " (" << fixed << setprecision(2) << kv.second << ")\n";
            found = true;
        }
    }
    if (!found) cout << "  Нет проблемных предметов.\n";

    cout << "\nТаблица оценок:\n";
    cout << setw(10) << "Студент";
    for (auto& subj : subjects) cout << setw(12) << subj;
    cout << "\n";
    for (int s = 0; s < nStudents; ++s) {
        cout << setw(10) << (s + 1);
        for (int p = 0; p < nSubjects; ++p) cout << setw(12) << grades[s][p];
        cout << "\n";
    }
}

// ==================== ЗАДАЧА 2 ====================

string caesarShift(const string& text, int shift) {
    string result = text;

    // Приводим сдвиг к диапазону 0..25
    shift = ((shift % 26) + 26) % 26;

    for (char& c : result) {
        unsigned char uc = (unsigned char)c;

        // Русские заглавные А-Я (коды 192-223 в Windows-1251)
        if (uc >= 192 && uc <= 223) {
            c = (char)(192 + ((uc - 192 + shift) % 32));
        }
        // Русские строчные а-я (коды 224-255 в Windows-1251)
        else if (uc >= 224 && uc <= 255) {
            c = (char)(224 + ((uc - 224 + shift) % 32));
        }
        // Латинские заглавные A-Z
        else if (uc >= 'A' && uc <= 'Z') {
            c = (char)('A' + ((uc - 'A' + shift) % 26));
        }
        // Латинские строчные a-z
        else if (uc >= 'a' && uc <= 'z') {
            c = (char)('a' + ((uc - 'a' + shift) % 26));
        }
    }
    return result;
}
void task2() {
    cout << "\n=== Задача 2. Текст-шифровальщик ===\n";

    string text = readLine("Введите текст: ");
    int shift = readInt("Введите сдвиг (может быть отрицательным): ");

    cout << "\nЗашифрованный текст: " << caesarShift(text, shift) << "\n";

    // Частота букв (русские + латинские)
    map<char, int> freq;
    for (char c : text) {
        unsigned char uc = (unsigned char)c;
        bool isCyrUpper = (uc >= 192 && uc <= 223);
        bool isCyrLower = (uc >= 224 && uc <= 255);
        bool isLatUpper = (uc >= 'A' && uc <= 'Z');
        bool isLatLower = (uc >= 'a' && uc <= 'z');

        if (isCyrUpper || isCyrLower || isLatUpper || isLatLower) {
            char lower = c;
            if (isCyrUpper) lower = (char)(uc + 32);
            else if (isLatUpper) lower = (char)(uc + 32);
            freq[lower]++;
        }
    }
    cout << "\nЧастота букв:\n";
    if (freq.empty()) {
        cout << "  Букв не найдено.\n";
    }
    else {
        for (auto& kv : freq) {
            cout << "  " << kv.first << ": " << kv.second << "\n";
        }
    }

    // Палиндромы (русские + латинские)
    cout << "\nСлова-палиндромы:\n";
    istringstream iss(text);
    string word;
    bool foundPal = false;
    while (iss >> word) {
        string clean;
        for (char c : word) {
            unsigned char uc = (unsigned char)c;
            if (uc >= 192 && uc <= 223) clean += (char)(uc + 32);      // русская заглавная -> строчная
            else if (uc >= 224 && uc <= 255) clean += (char)uc;         // русская строчная
            else if (uc >= 'A' && uc <= 'Z') clean += (char)(uc + 32);  // латинская заглавная -> строчная
            else if (uc >= 'a' && uc <= 'z') clean += (char)uc;         // латинская строчная
        }
        if (clean.size() > 1) {
            string rev = clean;
            reverse(rev.begin(), rev.end());
            if (rev == clean) {
                cout << "  " << word << "\n";
                foundPal = true;
            }
        }
    }
    if (!foundPal) cout << "  Не найдено.\n";

    // Статистика
    int chars = (int)text.size();
    int words = 0;
    istringstream iss2(text);
    string w;
    while (iss2 >> w) words++;
    int sentences = 0;
    for (char c : text) if (c == '.' || c == '!' || c == '?') sentences++;
    int digits = 0;
    for (char c : text) if (c >= '0' && c <= '9') digits++;

    cout << "\nСтатистика текста:\n";
    cout << "  Символов: " << chars << "\n";
    cout << "  Слов: " << words << "\n";
    cout << "  Предложений: " << sentences << "\n";
    cout << "  Цифр: " << digits << "\n";
}

// ==================== ЗАДАЧА 3 ====================

struct Student {
    string name;
    int age;
    double avg;
    vector<string> subjects;
};

void printStudent(const Student& s) {
    cout << "  Имя: " << s.name
        << ", возраст: " << s.age
        << ", средний балл: " << fixed << setprecision(2) << s.avg
        << ", предметы: ";
    for (size_t i = 0; i < s.subjects.size(); ++i) {
        if (i) cout << ", ";
        cout << s.subjects[i];
    }
    cout << "\n";
}

void task3() {
    cout << "\n=== Задача 3. База данных студентов ===\n";

    vector<Student> students;

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Добавить студента\n";
        cout << "2. Показать всех\n";
        cout << "3. Удалить студента\n";
        cout << "4. Изменить студента\n";
        cout << "5. Топ-5 по среднему баллу\n";
        cout << "6. Экспорт в файл\n";
        cout << "0. Назад\n";

        int choice = readInt("Выберите: ");
        if (choice == 0) break;

        try {
            if (choice == 1) {
                Student s;
                s.name = readLine("Имя: ");
                s.age = readInt("Возраст: ");
                s.avg = readDouble("Средний балл: ");
                string subs = readLine("Предметы через запятую: ");
                istringstream iss(subs);
                string item;
                while (getline(iss, item, ',')) {
                    size_t start = item.find_first_not_of(" ");
                    if (start != string::npos) s.subjects.push_back(item.substr(start));
                }
                students.push_back(s);
                cout << "Студент добавлен.\n";
            }
            else if (choice == 2) {
                if (students.empty()) cout << "Список пуст.\n";
                for (size_t i = 0; i < students.size(); ++i) {
                    cout << i << ". ";
                    printStudent(students[i]);
                }
            }
            else if (choice == 3) {
                int idx = readInt("Индекс для удаления: ");
                if (idx < 0 || idx >= (int)students.size()) throw out_of_range("Неверный индекс");
                students.erase(students.begin() + idx);
                cout << "Удалено.\n";
            }
            else if (choice == 4) {
                int idx = readInt("Индекс для изменения: ");
                if (idx < 0 || idx >= (int)students.size()) throw out_of_range("Неверный индекс");
                Student& s = students[idx];
                s.name = readLine("Новое имя: ");
                s.age = readInt("Новый возраст: ");
                s.avg = readDouble("Новый средний балл: ");
                cout << "Изменено.\n";
            }
            else if (choice == 5) {
                vector<Student> copy = students;
                sort(copy.begin(), copy.end(), [](const Student& a, const Student& b) {
                    return a.avg > b.avg;
                    });
                int cnt = min((int)copy.size(), 5);
                cout << "Топ-" << cnt << ":\n";
                for (int i = 0; i < cnt; ++i) {
                    cout << i + 1 << ". ";
                    printStudent(copy[i]);
                }
            }
            else if (choice == 6) {
                ofstream fout("students.txt");
                if (!fout) throw runtime_error("Не удалось открыть файл");
                for (auto& s : students) {
                    fout << s.name << ";" << s.age << ";" << s.avg << ";";
                    for (size_t i = 0; i < s.subjects.size(); ++i) {
                        if (i) fout << ",";
                        fout << s.subjects[i];
                    }
                    fout << "\n";
                }
                cout << "Сохранено в students.txt\n";
            }
            else {
                cout << "Неверный пункт.\n";
            }
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

// ==================== ЗАДАЧА 4 ====================

struct Book {
    string title;
    string author;
    int year;
    string genre;
    bool available;
};

void printBook(const Book& b) {
    cout << "  \"" << b.title << "\" — " << b.author
        << ", " << b.year << ", жанр: " << b.genre
        << ", " << (b.available ? "доступна" : "выдана") << "\n";
}

void task4() {
    cout << "\n=== Задача 4. Система управления библиотекой ===\n";

    vector<Book> books;
    books.push_back({ "Война и мир", "Толстой", 1869, "Роман", true });
    books.push_back({ "Преступление и наказание", "Достоевский", 1866, "Роман", true });
    books.push_back({ "Мастер и Маргарита", "Булгаков", 1967, "Роман", true });

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Показать каталог\n";
        cout << "2. Добавить книгу\n";
        cout << "3. Выдать/вернуть книгу\n";
        cout << "4. Поиск\n";
        cout << "5. Сортировка\n";
        cout << "0. Назад\n";

        int choice = readInt("Выберите: ");
        if (choice == 0) break;

        if (choice == 1) {
            for (auto& b : books) printBook(b);
        }
        else if (choice == 2) {
            Book b;
            b.title = readLine("Название: ");
            b.author = readLine("Автор: ");
            b.year = readInt("Год: ");
            b.genre = readLine("Жанр: ");
            b.available = true;
            books.push_back(b);
            cout << "Добавлено.\n";
        }
        else if (choice == 3) {
            int idx = readInt("Индекс книги: ");
            if (idx < 0 || idx >= (int)books.size()) {
                cout << "Неверный индекс.\n";
                continue;
            }
            books[idx].available = !books[idx].available;
            cout << "Статус изменён: " << (books[idx].available ? "доступна" : "выдана") << "\n";
        }
        else if (choice == 4) {
            string q = readLine("Введите строку для поиска (название/автор/жанр): ");
            for (auto& b : books) {
                if (b.title.find(q) != string::npos ||
                    b.author.find(q) != string::npos ||
                    b.genre.find(q) != string::npos) {
                    printBook(b);
                }
            }
        }
        else if (choice == 5) {
            cout << "1. По жанру (алфавит)\n2. По году (возрастание)\n";
            int sc = readInt("Выберите: ");
            if (sc == 1) {
                sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
                    return a.genre < b.genre;
                    });
            }
            else if (sc == 2) {
                sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
                    return a.year < b.year;
                    });
            }
            cout << "Отсортировано.\n";
        }
        else {
            cout << "Неверный пункт.\n";
        }
    }
}

// ==================== ГЛАВНОЕ МЕНЮ ====================

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    while (true) {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 6 ===\n";
        cout << "Задача 1. Умный анализатор успеваемости\n";
        cout << "Задача 2. Текст-шифровальщик\n";
        cout << "Задача 3. База данных студентов\n";
        cout << "Задача 4. Система управления библиотекой\n";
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
            else if (choice == 4) {
                do { task4(); } while (afterTask());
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