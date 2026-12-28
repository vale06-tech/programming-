// lab5.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>
#include <limits>
#include <iomanip>
#include <cctype>
#include <windows.h>

using namespace std;


string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}


int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Ошибка: введите целое число!\n";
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


string readString(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        s = trim(s);
        if (!s.empty()) return s;
        cout << "Ошибка: строка не может быть пустой!\n";
    }
}


bool afterTask() {
    while (true) {
        cout << "\nЗадача завершена.\n";
        cout << "1. Выполнить задачу еще раз\n";
        cout << "2. Вернуться в главное меню\n";
        int choice = readInt("Выберите действие: ");
        if (choice == 1) return true;
        if (choice == 2) return false;
        cout << "Неверный выбор!\n";
    }
}


void task1() {
    do {
        cout << "\n=== ЗАДАЧА 1: ПОГОДНАЯ СТАНЦИЯ ===\n";
        int weeks = readInt("Введите количество недель: ");
        if (weeks <= 0) {
            cout << "Количество недель должно быть > 0!\n";
            continue;
        }

        const int DAYS = 7;
        vector<vector<double>> temps(weeks, vector<double>(DAYS));
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<double> dist(-30.0, 35.0);

        for (int w = 0; w < weeks; ++w) {
            for (int d = 0; d < DAYS; ++d) {
                double t = dist(gen);
                try {
                    if (t < -60.0 || t > 60.0)
                        throw out_of_range("Температура вне диапазона [-60; 60]");
                    temps[w][d] = t;
                }
                catch (const out_of_range& e) {
                    cout << "Исключение: " << e.what() << "\n";
                    temps[w][d] = 0.0;
                }
            }
        }

        cout << "\nТемпературы по неделям:\n";
        cout << "Неделя |";
        for (int d = 1; d <= DAYS; ++d) cout << " День" << d << " |";
        cout << "\n";
        for (int w = 0; w < weeks; ++w) {
            cout << setw(6) << (w + 1) << " |";
            for (int d = 0; d < DAYS; ++d)
                cout << setw(6) << fixed << setprecision(1) << temps[w][d] << " |";
            cout << "\n";
        }

        map<string, double> avg;
        for (int w = 0; w < weeks; ++w) {
            double sum = accumulate(temps[w].begin(), temps[w].end(), 0.0);
            avg["Неделя " + to_string(w + 1)] = sum / DAYS;
        }

        cout << "\nСредняя температура по неделям:\n";
        for (const auto& p : avg)
            cout << p.first << ": " << fixed << setprecision(2) << p.second << "\n";

        auto minIt = min_element(avg.begin(), avg.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        auto maxIt = max_element(avg.begin(), avg.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });

        cout << "\nСамая холодная неделя: " << minIt->first
            << " (" << fixed << setprecision(2) << minIt->second << ")\n";
        cout << "Самая тёплая неделя: " << maxIt->first
            << " (" << fixed << setprecision(2) << maxIt->second << ")\n";

        for (int w = 0; w < weeks; ++w)
            sort(temps[w].begin(), temps[w].end());

        cout << "\nТемпературы после сортировки по возрастанию:\n";
        for (int w = 0; w < weeks; ++w) {
            cout << "Неделя " << (w + 1) << ": ";
            for (double t : temps[w])
                cout << fixed << setprecision(1) << t << " ";
            cout << "\n";
        }
    } while (afterTask());
}


void task2() {
    do {
        cout << "\n=== ЗАДАЧА 2: ГОЛОСОВАНИЕ ЗА ФИЛЬМ ===\n";
        int n = readInt("Введите количество голосующих: ");
        if (n <= 0) {
            cout << "Количество должно быть > 0!\n";
            continue;
        }

        map<string, double> votes;
        map<string, int> counts;

        for (int i = 0; i < n; ++i) {
            cout << "\nГолосующий #" << (i + 1) << ":\n";
            string film = readString("  Название фильма: ");
            int score = readInt("  Оценка (1-10): ");
            if (score < 1 || score > 10) {
                cout << "Оценка должна быть от 1 до 10! Голос не учтён.\n";
                continue;
            }
            int oldCount = counts[film];
            double oldAvg = votes[film];
            counts[film] = oldCount + 1;
            votes[film] = (oldAvg * oldCount + score) / counts[film];
        }

        if (votes.empty()) {
            cout << "Нет учтённых голосов!\n";
            continue;
        }

        cout << "\nВсе фильмы:\n";
        for (const auto& para : votes)
            cout << para.first << " — средний балл: "
            << fixed << setprecision(2) << para.second
            << ", голосов: " << counts[para.first] << "\n";

        vector<pair<string, double>> sorted(votes.begin(), votes.end());
        sort(sorted.begin(), sorted.end(),
            [](const auto& a, const auto& b) { return a.second > b.second; });

        cout << "\nФильмы по убыванию средней оценки:\n";
        for (const auto& p : sorted)
            cout << p.first << ": " << fixed << setprecision(2) << p.second << "\n";

        cout << "\nТоп-3 лучших:\n";
        for (int i = 0; i < 3 && i < (int)sorted.size(); ++i)
            cout << (i + 1) << ". " << sorted[i].first
            << " (" << fixed << setprecision(2) << sorted[i].second << ")\n";

        cout << "\nТоп-3 худших:\n";
        int sz = sorted.size();
        for (int i = 0; i < 3 && i < sz; ++i)
            cout << (i + 1) << ". " << sorted[sz - 1 - i].first
            << " (" << fixed << setprecision(2) << sorted[sz - 1 - i].second << ")\n";

        string query = readString("\nВведите название фильма для поиска: ");
        auto it = find_if(sorted.begin(), sorted.end(),
            [&](const auto& p) { return p.first == query; });
        if (it != sorted.end())
            cout << "Найден: " << it->first
            << " — средний балл " << fixed << setprecision(2) << it->second << "\n";
        else
            cout << "Фильм не найден!\n";
    } while (afterTask());
}


struct Track {
    string title;
    string artist;
    int duration = 0; 
    string genre;
};

void task3() {
    do {
        cout << "\n=== ЗАДАЧА 3: МУЗЫКАЛЬНЫЙ ПЛЕЙЛИСТ ===\n";
        int n = readInt("Введите количество треков: ");
        if (n <= 0) {
            cout << "Количество должно быть > 0!\n";
            continue;
        }

        vector<Track> playlist;
        for (int i = 0; i < n; ++i) {
            cout << "\nТрек #" << (i + 1) << ":\n";
            Track t;
            t.title = readString("  Название: ");
            t.artist = readString("  Исполнитель: ");
            t.duration = readInt("  Длительность (сек): ");
            if (t.duration <= 0) {
                cout << "Длительность должна быть > 0! Трек пропущен.\n";
                continue;
            }
            t.genre = readString("  Жанр: ");
            playlist.push_back(t);
        }

        if (playlist.empty()) {
            cout << "Плейлист пуст!\n";
            continue;
        }

        cout << "\nВесь плейлист:\n";
        for (const auto& t : playlist)
            cout << t.artist << " — " << t.title
            << " (" << t.duration << " сек, " << t.genre << ")\n";

        vector<Track> byDuration = playlist;
        sort(byDuration.begin(), byDuration.end(),
            [](const Track& a, const Track& b) { return a.duration < b.duration; });

        cout << "\nПо длительности (возрастание):\n";
        for (const auto& t : byDuration)
            cout << t.artist << " — " << t.title << " (" << t.duration << " сек)\n";

        vector<Track> byArtist = playlist;
        sort(byArtist.begin(), byArtist.end(),
            [](const Track& a, const Track& b) { return a.artist < b.artist; });

        cout << "\nПо исполнителю (алфавит):\n";
        for (const auto& t : byArtist)
            cout << t.artist << " — " << t.title << "\n";

        string query = readString("\nВведите название трека для поиска: ");
        auto it = find_if(playlist.begin(), playlist.end(),
            [&](const Track& t) { return t.title == query; });
        if (it != playlist.end())
            cout << "Найден: " << it->artist << " — " << it->title
            << " (" << it->duration << " сек)\n";
        else
            cout << "Трек не найден!\n";

        int longCount = count_if(playlist.begin(), playlist.end(),
            [](const Track& t) { return t.duration > 300; });
        cout << "\nТреков длиннее 5 минут: " << longCount << "\n";

        int totalSec = 0;
        for (const auto& t : playlist) totalSec += t.duration;
        int hours = totalSec / 3600;
        int minutes = (totalSec % 3600) / 60;
        int seconds = totalSec % 60;
        cout << "Общая длительность: "
            << hours << ":" << setw(2) << setfill('0') << minutes
            << ":" << setw(2) << setfill('0') << seconds << setfill(' ') << "\n";
    } while (afterTask());
}



struct Train {
    string number;
    string from;
    string to;
    string time; 
};

bool isValidTime(const string& time) {
    if (time.size() != 5 || time[2] != ':') return false;
    int h, m;
    try {
        h = stoi(time.substr(0, 2));
        m = stoi(time.substr(3, 2));
    }
    catch (...) {
        return false;
    }
    return h >= 0 && h <= 23 && m >= 0 && m <= 59;
}

void task4() {
    do {
        cout << "\n=== ЗАДАЧА 4: РАСПИСАНИЕ ПОЕЗДОВ ===\n";
        int n = readInt("Введите количество поездов: ");
        if (n <= 0) {
            cout << "Количество должно быть > 0!\n";
            continue;
        }

        vector<Train> trains;
        for (int i = 0; i < n; ++i) {
            cout << "\nПоезд #" << (i + 1) << ":\n";
            Train t;
            t.number = readString("  Номер поезда: ");
            t.from = readString("  Станция отправления: ");
            t.to = readString("  Станция назначения: ");
            string time = readString("  Время отправления (чч:мм): ");

            try {
                if (!isValidTime(time))
                    throw invalid_argument("Некорректное время: " + time);
                t.time = time;
            }
            catch (const invalid_argument& e) {
                cout << "Исключение: " << e.what() << " - поезд пропущен.\n";
                continue;
            }
            trains.push_back(t);
        }

        if (trains.empty()) {
            cout << "Нет добавленных поездов!\n";
            continue;
        }

        cout << "\nРасписание поездов:\n";
        for (const auto& t : trains)
            cout << t.number << " | " << t.from << " -> " << t.to
            << " | " << t.time << "\n";

        vector<Train> sorted = trains;
        sort(sorted.begin(), sorted.end(),
            [](const Train& a, const Train& b) { return a.time < b.time; });

        cout << "\nОтсортировано по времени отправления:\n";
        for (const auto& t : sorted)
            cout << t.time << " - " << t.number
            << " (" << t.from << " -> " << t.to << ")\n";

        map<string, int> stats;
        for (const auto& t : trains) stats[t.to]++;

        cout << "\nСтатистика по станциям назначения:\n";
        for (const auto& p : stats)
            cout << p.first << ": " << p.second << " поезд(ов)\n";
    } while (afterTask());
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
   

    while (true) {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 5 ===\n";
        cout << "1. Погодная станция\n";
        cout << "2. Голосование за фильм\n";
        cout << "3. Музыкальный плейлист\n";
        cout << "4. Расписание поездов\n";
        cout << "0. Выход\n";

        int choice = readInt("Выберите задачу: ");
        switch (choice) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case 4: task4(); break;
        case 0:
            cout << "Выход из программы.\n";
            return 0;
        default:
            cout << "Неверный выбор! Введите 0-4.\n";
        }
    }
    return 0;
}
