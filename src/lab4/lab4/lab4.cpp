// lab4.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cctype>
#include <limits>
#include <iomanip>
#include <windows.h>
#include <string>

using namespace std;

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}


string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// ==================== ЗАДАЧА 1: АНАЛИЗАТОР УСПЕВАЕМОСТИ ГРУППЫ ====================

void task1() {
    cout << "\n=== ЗАДАЧА 1. АНАЛИЗАТОР УСПЕВАЕМОСТИ ГРУППЫ ===\n";

    const int N = 15;
    int grades[N];

    srand((unsigned)time(nullptr));
    for (int i = 0; i < N; i++) {
        grades[i] = 2 + rand() % 4;
    }

    cout << "Оценки группы: ";
    for (int i = 0; i < N; i++) cout << grades[i] << " ";
    cout << "\n";

  
    double sum = 0;
    for (int i = 0; i < N; i++) sum += grades[i];
    double avg = sum / N;

    
    int failing = 0, excellent = 0;
    int count[6] = { 0 }; 
    for (int i = 0; i < N; i++) {
        if (grades[i] < 3) failing++;
        if (grades[i] == 5) excellent++;
        if (grades[i] >= 2 && grades[i] <= 5) count[grades[i]]++;
    }

    
    int mode = 2, maxFreq = count[2];
    for (int g = 3; g <= 5; g++) {
        if (count[g] > maxFreq) {
            maxFreq = count[g];
            mode = g;
        }
    }

    cout << fixed << setprecision(2);
    cout << "Средний балл группы: " << avg << "\n";
    cout << "Неуспевающих (оценка < 3): " << failing << "\n";
    cout << "Отличников (оценка = 5): " << excellent
        << " (" << (excellent * 100.0 / N) << "%)\n";
    cout << "Мода (самая частая оценка): " << mode
        << " (встречается " << maxFreq << " раз)\n";
    cout << "Пятёрок: " << count[5] << "\n";
    cout << "Четвёрок: " << count[4] << "\n";
    cout << "Троек: " << count[3] << "\n";
    cout << "Двоек: " << count[2] << "\n";
}

// ==================== ЗАДАЧА 2: УМНЫЙ КАЛЬКУЛЯТОР С ИСТОРИЕЙ ====================

struct Operation {
    double a, b, result;
    char op;
    bool valid;
};


double addPtr(const double* a, const double* b) { return *a + *b; }
double subPtr(const double* a, const double* b) { return *a - *b; }
double mulPtr(const double* a, const double* b) { return *a * *b; }
double divPtr(const double* a, const double* b) {
    if (*b == 0) throw runtime_error("Деление на ноль");
    return *a / *b;
}


void swapPtr(double* a, double* b) {
    double tmp = *a;
    *a = *b;
    *b = tmp;
}


void minMaxPtr(const double* arr, int n, double* minVal, double* maxVal) {
    *minVal = *arr;
    *maxVal = *arr;
    for (int i = 1; i < n; i++) {
        if (*(arr + i) < *minVal) *minVal = *(arr + i);
        if (*(arr + i) > *maxVal) *maxVal = *(arr + i);
    }
}

void task2() {
    cout << "\n=== ЗАДАЧА 2. УМНЫЙ КАЛЬКУЛЯТОР С ИСТОРИЕЙ ===\n";

    const int HIST_SIZE = 5;
    Operation history[HIST_SIZE];
    int histCount = 0;

    bool running = true;
    while (running) {
        cout << "\n--- МЕНЮ КАЛЬКУЛЯТОРА ---\n";
        cout << "1. Выполнить операцию (+, -, *, /)\n";
        cout << "2. Просмотреть историю (последние 5)\n";
        cout << "3. Обмен значений двух переменных (через указатели)\n";
        cout << "4. Найти min и max из массива (через указатели)\n";
        cout << "0. Назад\n";
        int choice = readInt("Выберите действие: ");

        switch (choice) {
        case 1: {
            double a, b;
            cout << "Введите первое число: ";
            cin >> a;
            cout << "Введите второе число: ";
            cin >> b;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            char op;
            cout << "Введите операцию (+ - * /): ";
            cin >> op;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            double res = 0;
            bool ok = true;
            try {
                switch (op) {
                case '+': res = addPtr(&a, &b); break;
                case '-': res = subPtr(&a, &b); break;
                case '*': res = mulPtr(&a, &b); break;
                case '/': res = divPtr(&a, &b); break;
                default: ok = false; cout << "Неизвестная операция.\n"; break;
                }
            }
            catch (const exception& e) {
                ok = false;
                cout << "Ошибка: " << e.what() << "\n";
            }

            if (ok) {
                cout << "Результат: " << a << " " << op << " " << b << " = " << res << "\n";
               
                Operation opRec{ a, b, res, op, true };
                if (histCount < HIST_SIZE) {
                    history[histCount++] = opRec;
                }
                else {
                    for (int i = 0; i < HIST_SIZE - 1; i++) history[i] = history[i + 1];
                    history[HIST_SIZE - 1] = opRec;
                }
            }
            break;
        }
        case 2: {
            if (histCount == 0) {
                cout << "История пуста.\n";
            }
            else {
                cout << "\n=== ИСТОРИЯ ОПЕРАЦИЙ ===\n";
                for (int i = 0; i < histCount; i++) {
                    cout << i + 1 << ". " << history[i].a << " "
                        << history[i].op << " " << history[i].b
                        << " = " << history[i].result << "\n";
                }
            }
            break;
        }
        case 3: {
            double x, y;
            cout << "Введите x: "; cin >> x;
            cout << "Введите y: "; cin >> y;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "До обмена: x = " << x << ", y = " << y << "\n";
            swapPtr(&x, &y);
            cout << "После обмена: x = " << x << ", y = " << y << "\n";
            break;
        }
        case 4: {
            int n = readInt("Введите количество чисел: ");
            if (n <= 0) { cout << "Некорректное количество.\n"; break; }
            double* arr = new double[n];
            for (int i = 0; i < n; i++) {
                cout << "Число " << i + 1 << ": ";
                cin >> arr[i];
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            double mn, mx;
            minMaxPtr(arr, n, &mn, &mx);
            cout << "Минимум: " << mn << "\n";
            cout << "Максимум: " << mx << "\n";
            delete[] arr;
            break;
        }
        case 0:
            running = false;
            break;
        default:
            cout << "Неверный пункт меню.\n";
        }
    }
}

// ==================== ЗАДАЧА 3: ДЕТЕКТОР ПАЛИНДРОМОВ И АНАГРАММ ====================

const int MAX_LEN = 256;


void cleanString(const char* src, char* dst) {
    int j = 0;
    for (int i = 0; src[i] != '\0'; i++) {
        unsigned char c = (unsigned char)src[i];
        if (isalpha(c)) {
            dst[j++] = (char)tolower(c);
        }
    }
    dst[j] = '\0';
}


bool isPalindrome(const char* s) {
    const char* left = s;
    const char* right = s + strlen(s) - 1;
    while (left < right) {
        if (*left != *right) return false;
        left++;
        right--;
    }
    return true;
}


void reversePtr(char* s) {
    char* left = s;
    char* right = s + strlen(s) - 1;
    while (left < right) {
        char tmp = *left;
        *left = *right;
        *right = tmp;
        left++;
        right--;
    }
}


bool isAnagram(const char* a, const char* b) {
    if (strlen(a) != strlen(b)) return false;
    int freq[256] = { 0 };
    for (int i = 0; a[i] != '\0'; i++) freq[(unsigned char)a[i]]++;
    for (int i = 0; b[i] != '\0'; i++) freq[(unsigned char)b[i]]--;
    for (int i = 0; i < 256; i++) if (freq[i] != 0) return false;
    return true;
}


int countWords(const char* s) {
    int count = 0;
    bool inWord = false;
    for (int i = 0; s[i] != '\0'; i++) {
        if (isalpha((unsigned char)s[i])) {
            if (!inWord) { count++; inWord = true; }
        }
        else {
            inWord = false;
        }
    }
    return count;
}


int longestWord(const char* s, char* out) {
    int bestLen = 0;
    const char* bestStart = nullptr;
    int curLen = 0;
    const char* curStart = nullptr;
    for (int i = 0; ; i++) {
        if (isalpha((unsigned char)s[i])) {
            if (curLen == 0) curStart = s + i;
            curLen++;
        }
        else {
            if (curLen > bestLen) {
                bestLen = curLen;
                bestStart = curStart;
            }
            curLen = 0;
            if (s[i] == '\0') break;
        }
    }
    if (bestStart && bestLen > 0) {
        for (int i = 0; i < bestLen; i++) out[i] = bestStart[i];
        out[bestLen] = '\0';
    }
    else {
        out[0] = '\0';
    }
    return bestLen;
}

void task3() {
    cout << "\n=== ЗАДАЧА 3. ДЕТЕКТОР ПАЛИНДРОМОВ И АНАГРАММ ===\n";

    char input[MAX_LEN];
    cout << "Введите строку (до " << MAX_LEN - 1 << " символов): ";
    cin.getline(input, MAX_LEN);

    char cleaned[MAX_LEN];
    cleanString(input, cleaned);

    cout << "Очищенная строка: " << cleaned << "\n";
    cout << "Палиндром: " << (isPalindrome(cleaned) ? "да" : "нет") << "\n";

    char reversed[MAX_LEN];
    strcpy(reversed, cleaned);
    reversePtr(reversed);
    cout << "Реверс строки: " << reversed << "\n";

    cout << "Количество слов: " << countWords(input) << "\n";

    char longest[MAX_LEN];
    int len = longestWord(input, longest);
    cout << "Самое длинное слово: " << longest << " (длина " << len << ")\n";


    cout << "\nПроверка анаграмм.\n";
    char s1[MAX_LEN], s2[MAX_LEN];
    cout << "Введите первую строку: ";
    cin.getline(s1, MAX_LEN);
    cout << "Введите вторую строку: ";
    cin.getline(s2, MAX_LEN);

    char c1[MAX_LEN], c2[MAX_LEN];
    cleanString(s1, c1);
    cleanString(s2, c2);
    cout << "Анаграммы: " << (isAnagram(c1, c2) ? "да" : "нет") << "\n";
}

// ==================== ЗАДАЧА 4: ТРАНСПОНИРОВАНИЕ МАТРИЦЫ ====================

void task4() {
    cout << "\n=== ЗАДАЧА 4. ТРАНСПОНИРОВАНИЕ МАТРИЦЫ ===\n";

    int M = readInt("Введите количество строк M: ");
    int N = readInt("Введите количество столбцов N: ");
    if (M <= 0 || N <= 0) {
        cout << "Ошибка: размеры должны быть положительными.\n";
        return;
    }

 
    int** matrix = new int* [M];
    for (int i = 0; i < M; i++) matrix[i] = new int[N];

    srand((unsigned)time(nullptr));
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            matrix[i][j] = rand() % 90 + 10;

    cout << "\nИсходная матрица:\n";
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) cout << setw(5) << matrix[i][j];
        cout << "\n";
    }

    
    cout << "\nСуммы по строкам:\n";
    for (int i = 0; i < M; i++) {
        int s = 0;
        for (int j = 0; j < N; j++) s += matrix[i][j];
        cout << "Строка " << i + 1 << ": " << s << "\n";
    }
    cout << "Суммы по столбцам:\n";
    for (int j = 0; j < N; j++) {
        int s = 0;
        for (int i = 0; i < M; i++) s += matrix[i][j];
        cout << "Столбец " << j + 1 << ": " << s << "\n";
    }

  
    int** transposed = new int* [N];
    for (int i = 0; i < N; i++) transposed[i] = new int[M];
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            transposed[j][i] = matrix[i][j];

    cout << "\nТранспонированная матрица:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) cout << setw(5) << transposed[i][j];
        cout << "\n";
    }

  
    for (int i = 0; i < M; i++) delete[] matrix[i];
    delete[] matrix;
    for (int i = 0; i < N; i++) delete[] transposed[i];
    delete[] transposed;

    cout << "Память освобождена.\n";
}

// ==================== ЗАДАЧА 5: СИСТЕМА УПРАВЛЕНИЯ БИБЛИОТЕКОЙ КНИГ ====================

struct Book {
    char* title;
    char* author;
    int year;
};


char* copyString(const char* src) {
    int len = (int)strlen(src);
    char* dst = new char[len + 1];
    strcpy(dst, src);
    return dst;
}

void printBooks(Book* books, int count) {
    if (count == 0) {
        cout << "Каталог пуст.\n";
        return;
    }
    cout << "\n=== СПИСОК КНИГ ===\n";
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". \"" << books[i].title << "\" — "
            << books[i].author << ", " << books[i].year << "\n";
    }
}

void task5() {
    cout << "\n=== ЗАДАЧА 5. СИСТЕМА УПРАВЛЕНИЯ БИБЛИОТЕКОЙ КНИГ ===\n";

    Book* books = nullptr;
    int count = 0;

    bool running = true;
    while (running) {
        cout << "\n--- МЕНЮ БИБЛИОТЕКИ ---\n";
        cout << "1. Добавить книгу\n";
        cout << "2. Просмотреть все книги\n";
        cout << "3. Поиск по названию или автору\n";
        cout << "4. Вывод книг определённого автора\n";
        cout << "5. Удалить книгу\n";
        cout << "6. Сортировка по году издания\n";
        cout << "0. Назад\n";
        int choice = readInt("Выберите действие: ");

        switch (choice) {
        case 1: {
            string t = readLine("Название: ");
            string a = readLine("Автор: ");
            int y = readInt("Год издания: ");

            Book* newBooks = new Book[count + 1];
            for (int i = 0; i < count; i++) newBooks[i] = books[i];
            newBooks[count].title = copyString(t.c_str());
            newBooks[count].author = copyString(a.c_str());
            newBooks[count].year = y;

            if (books) delete[] books;
            books = newBooks;
            count++;
            cout << "Книга добавлена.\n";
            break;
        }
        case 2:
            printBooks(books, count);
            break;
        case 3: {
            string q = readLine("Введите название или автора: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (strstr(books[i].title, q.c_str()) || strstr(books[i].author, q.c_str())) {
                    cout << "\"" << books[i].title << "\" — " << books[i].author
                        << ", " << books[i].year << "\n";
                    found = true;
                }
            }
            if (!found) cout << "Книги не найдены.\n";
            break;
        }
        case 4: {
            string a = readLine("Введите автора: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (strcmp(books[i].author, a.c_str()) == 0) {
                    cout << "\"" << books[i].title << "\", " << books[i].year << "\n";
                    found = true;
                }
            }
            if (!found) cout << "Книги этого автора не найдены.\n";
            break;
        }
        case 5: {
            if (count == 0) { cout << "Каталог пуст.\n"; break; }
            int idx = readInt("Номер книги для удаления: ") - 1;
            if (idx < 0 || idx >= count) { cout << "Неверный номер.\n"; break; }
            delete[] books[idx].title;
            delete[] books[idx].author;
            for (int i = idx; i < count - 1; i++) books[i] = books[i + 1];
            count--;
            cout << "Книга удалена.\n";
            break;
        }
        case 6: {
          
            for (int i = 0; i < count - 1; i++) {
                for (int j = 0; j < count - i - 1; j++) {
                    if (books[j].year > books[j + 1].year) {
                        Book tmp = books[j];
                        books[j] = books[j + 1];
                        books[j + 1] = tmp;
                    }
                }
            }
            cout << "Книги отсортированы по году.\n";
            printBooks(books, count);
            break;
        }
        case 0:
            running = false;
            break;
        default:
            cout << "Неверный пункт меню.\n";
        }
    }

  
    for (int i = 0; i < count; i++) {
        delete[] books[i].title;
        delete[] books[i].author;
    }
    delete[] books;
    cout << "Память освобождена.\n";
}

// ==================== ГЛАВНОЕ МЕНЮ ====================

void runTask(int taskNumber) {
    switch (taskNumber) {
    case 1: task1(); break;
    case 2: task2(); break;
    case 3: task3(); break;
    case 4: task4(); break;
    case 5: task5(); break;
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    bool exitProgram = false;

    while (!exitProgram) {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 4 ===\n";
        cout << "1. Анализатор успеваемости группы\n";
        cout << "2. Умный калькулятор с историей операций\n";
        cout << "3. Детектор палиндромов и анаграмм\n";
        cout << "4. Транспонирование матрицы произвольного размера\n";
        cout << "5. Система управления библиотекой книг\n";
        cout << "0. Выход\n";

        int choice = readInt("Выберите задачу: ");

        if (choice == 0) {
            exitProgram = true;
        }
        else if (choice >= 1 && choice <= 5) {
            runTask(choice);

            bool backToMenu = false;
            while (!backToMenu) {
                cout << "\nЗадача завершена.\n";
                cout << "1. Выполнить задачу еще раз\n";
                cout << "2. Вернуться в главное меню\n";
                int action = readInt("Выберите действие: ");

                if (action == 1) {
                    runTask(choice);
                }
                else if (action == 2) {
                    backToMenu = true;
                }
                else {
                    cout << "Неверный пункт. Попробуйте снова.\n";
                }
            }
        }
        else {
            cout << "Неверный пункт меню. Попробуйте снова.\n";
        }
    }

    cout << "\nПрограмма завершена. До свидания!\n";
    return 0;
}
