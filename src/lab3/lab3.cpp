// lab3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <cctype>

using namespace std;

int readInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {
            cin.clear();
            continue;
        }
        
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            cout << "Ошибка: пустой ввод. Повторите.\n";
            continue;
        }
        size_t end = s.find_last_not_of(" \t\r\n");
        s = s.substr(start, end - start + 1);

        bool ok = true;
        size_t i = 0;
        if (s[0] == '-' || s[0] == '+') i = 1;
        if (i == s.size()) ok = false;
        for (; i < s.size(); ++i) {
            if (!isdigit(static_cast<unsigned char>(s[i]))) { ok = false; break; }
        }
        if (!ok) {
            cout << "Ошибка: введите целое число.\n";
            continue;
        }

        long long val = 0;
        try {
            val = stoll(s);
        }
        catch (...) {
            cout << "Ошибка: число слишком большое.\n";
            continue;
        }
        if (val < minVal || val > maxVal) {
            cout << "Ошибка: число должно быть в диапазоне [" << minVal << ", " << maxVal << "].\n";
            continue;
        }
        return static_cast<int>(val);
    }
}


char readChar(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) { cin.clear(); continue; }
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            cout << "Ошибка: пустой ввод.\n";
            continue;
        }
        return s[start];
    }
}


string readLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) { cin.clear(); continue; }
        if (s.empty()) {
            cout << "Ошибка: строка не должна быть пустой.\n";
            continue;
        }
        return s;
    }
}



bool isLucky(int number) {
    if (number < 0 || number > 999999) return false;
    int sum1 = 0, sum2 = 0;
    int tmp = number;
    for (int i = 0; i < 3; ++i) {
        sum1 += tmp % 10;
        tmp /= 10;
    }
    for (int i = 0; i < 3; ++i) {
        sum2 += tmp % 10;
        tmp /= 10;
    }
    return sum1 == sum2;
}

int countLuckyInRange(int from, int to) {
    if (from > to) { int t = from; from = to; to = t; }
    if (from < 0) from = 0;
    if (to > 999999) to = 999999;
    int count = 0;
    for (int n = from; n <= to; ++n) {
        if (isLucky(n)) ++count;
    }
    return count;
}

void printFirstNLucky(int n) {
    if (n <= 0) { cout << "Количество должно быть положительным.\n"; return; }
    int found = 0;
    for (int num = 0; num <= 999999 && found < n; ++num) {
        if (isLucky(num)) {
            cout.width(6);
            cout.fill('0');
            cout << num << " ";
            cout.fill(' ');
            ++found;
            if (found % 10 == 0) cout << "\n";
        }
    }
    cout << "\n";
    if (found < n) cout << "Найдено только " << found << " счастливых билетов.\n";
}

void task1() {
    cout << "\n--- Задача 1. Счастливые билеты ---\n";
    int num = readInt("Введите номер билета (0..999999): ", 0, 999999);
    cout << "Билет " << num << (isLucky(num) ? " счастливый.\n" : " не счастливый.\n");

    int from = readInt("Введите начало диапазона (0..999999): ", 0, 999999);
    int to = readInt("Введите конец диапазона (0..999999): ", 0, 999999);
    cout << "Счастливых билетов в диапазоне: " << countLuckyInRange(from, to) << "\n";

    int n = readInt("Сколько первых счастливых билетов вывести (1..100): ", 1, 100);
    printFirstNLucky(n);
}



void drawFirTree(int height, char needle, char trunk) {
    if (height <= 0) { cout << "Высота должна быть положительной.\n"; return; }
    for (int row = 1; row <= height; ++row) {
        for (int sp = 0; sp < height - row; ++sp) cout << ' ';
        for (int st = 0; st < 2 * row - 1; ++st) cout << needle;
        cout << "\n";
    }
    int trunkHeight = 2;
    int trunkWidth = 1;
    for (int i = 0; i < trunkHeight; ++i) {
        for (int sp = 0; sp < height - 1; ++sp) cout << ' ';
        for (int st = 0; st < trunkWidth; ++st) cout << trunk;
        cout << "\n";
    }
}

void drawDiamond(int size, char symbol) {
    if (size <= 0) { cout << "Размер должен быть положительным.\n"; return; }
    
    for (int row = 1; row <= size; ++row) {
        for (int sp = 0; sp < size - row; ++sp) cout << ' ';
        for (int st = 0; st < 2 * row - 1; ++st) cout << symbol;
        cout << "\n";
    }
    
    for (int row = size - 1; row >= 1; --row) {
        for (int sp = 0; sp < size - row; ++sp) cout << ' ';
        for (int st = 0; st < 2 * row - 1; ++st) cout << symbol;
        cout << "\n";
    }
}

void task2() {
    cout << "\n--- Задача 2. Ёлочка и ромб ---\n";
    int h = readInt("Введите высоту ёлки (1..50): ", 1, 50);
    char needle = readChar("Введите символ иголок: ");
    char trunk = readChar("Введите символ ствола: ");
    drawFirTree(h, needle, trunk);

    int size = readInt("Введите размер ромба (1..50): ", 1, 50);
    char sym = readChar("Введите символ ромба: ");
    drawDiamond(size, sym);
}


void fillRandom(int arr[], int n) {
    for (int i = 0; i < n; ++i) {
        arr[i] = rand() % 100 + 1; 
    }
}

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << "\n";
}

void splitEvenOdd(const int src[], int n, int evenArr[], int& evenCount, int oddArr[], int& oddCount) {
    evenCount = 0;
    oddCount = 0;
    for (int i = 0; i < n; ++i) {
        if (src[i] % 2 == 0) evenArr[evenCount++] = src[i];
        else oddArr[oddCount++] = src[i];
    }
}

int maxEven(const int arr[], int n) {
    int maxVal = -1;
    for (int i = 0; i < n; ++i) {
        if (arr[i] % 2 == 0 && arr[i] > maxVal) maxVal = arr[i];
    }
    return maxVal;
}

int minOdd(const int arr[], int n) {
    int minVal = -1;
    for (int i = 0; i < n; ++i) {
        if (arr[i] % 2 != 0) {
            if (minVal == -1 || arr[i] < minVal) minVal = arr[i];
        }
    }
    return minVal;
}

void task3() {
    cout << "\n--- Задача 3. Чётные и нечётные ---\n";
    int n = readInt("Введите размер массива (1..1000): ", 1, 1000);
    int* arr = new int[n];
    int* evenArr = new int[n];
    int* oddArr = new int[n];

    fillRandom(arr, n);
    cout << "Исходный массив: ";
    printArray(arr, n);

    int evenCount, oddCount;
    splitEvenOdd(arr, n, evenArr, evenCount, oddArr, oddCount);

    cout << "Чётные (" << evenCount << "): ";
    printArray(evenArr, evenCount);
    cout << "Нечётные (" << oddCount << "): ";
    printArray(oddArr, oddCount);

    cout << "Максимальное чётное: " << maxEven(arr, n) << "\n";
    cout << "Минимальное нечётное: " << minOdd(arr, n) << "\n";

    delete[] arr;
    delete[] evenArr;
    delete[] oddArr;
}



void swapValues(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}


void reverseRange(int arr[], int l, int r) {
    while (l < r) {
        swapValues(arr[l], arr[r]);
        ++l;
        --r;
    }
}

void rotateLeft(int arr[], int size, int k) {
    if (size <= 0) return;
    k %= size;
    if (k < 0) k += size;
    if (k == 0) return;
    reverseRange(arr, 0, k - 1);
    reverseRange(arr, k, size - 1);
    reverseRange(arr, 0, size - 1);
}

void rotateRight(int arr[], int size, int k) {
    if (size <= 0) return;
    k %= size;
    if (k < 0) k += size;
    if (k == 0) return;
    rotateLeft(arr, size, size - k);
}

void task4() {
    cout << "\n--- Задача 4. Сдвиг массива ---\n";
    int n = readInt("Введите размер массива (1..1000): ", 1, 1000);
    int* arr = new int[n];
    cout << "Введите элементы массива:\n";
    for (int i = 0; i < n; ++i) {
        arr[i] = readInt("  arr[" + to_string(i) + "] = ", -100000, 100000);
    }

    cout << "Исходный массив: ";
    printArray(arr, n);

    int kLeft = readInt("Сдвиг влево на k (0..1000): ", 0, 1000);
    int* copy1 = new int[n];
    for (int i = 0; i < n; ++i) copy1[i] = arr[i];
    rotateLeft(copy1, n, kLeft);
    cout << "После сдвига влево на " << kLeft << ": ";
    printArray(copy1, n);
    delete[] copy1;

    int kRight = readInt("Сдвиг вправо на k (0..1000): ", 0, 1000);
    int* copy2 = new int[n];
    for (int i = 0; i < n; ++i) copy2[i] = arr[i];
    rotateRight(copy2, n, kRight);
    cout << "После сдвига вправо на " << kRight << ": ";
    printArray(copy2, n);
    delete[] copy2;

    delete[] arr;
}


int countChar(const string& s, char c) {
    int count = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == c) ++count;
    }
    return count;
}

int countWords(const string& s) {
    int count = 0;
    bool inWord = false;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] != ' ' && s[i] != '\t') {
            if (!inWord) { ++count; inWord = true; }
        }
        else {
            inWord = false;
        }
    }
    return count;
}

string removeChar(const string& s, char c) {
    string result;
    result.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] != c) result += s[i];
    }
    return result;
}

string replaceChar(const string& s, char from, char to) {
    string result = s;
    for (size_t i = 0; i < result.size(); ++i) {
        if (result[i] == from) result[i] = to;
    }
    return result;
}

string capitalizeWords(const string& s) {
    string result = s;
    bool newWord = true;
    for (size_t i = 0; i < result.size(); ++i) {
        if (result[i] == ' ' || result[i] == '\t') {
            newWord = true;
        }
        else {
            if (newWord) {
                result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
                newWord = false;
            }
        }
    }
    return result;
}

string longestWord(const string& s) {
    string best;
    string cur;
    for (size_t i = 0; i <= s.size(); ++i) {
        if (i < s.size() && s[i] != ' ' && s[i] != '\t') {
            cur += s[i];
        }
        else {
            if (cur.size() > best.size()) best = cur;
            cur.clear();
        }
    }
    return best;
}

void task5() {
    cout << "\n--- Задача 5. Строка: подсчёт и замена ---\n";
    string s = readLine("Введите строку: ");

    char c = readChar("Введите символ для подсчёта: ");
    cout << "Символ '" << c << "' встречается " << countChar(s, c) << " раз.\n";

    cout << "Количество слов: " << countWords(s) << "\n";

    char rem = readChar("Введите символ для удаления: ");
    cout << "После удаления: " << removeChar(s, rem) << "\n";

    char from = readChar("Введите символ для замены: ");
    char to = readChar("Введите новый символ: ");
    cout << "После замены: " << replaceChar(s, from, to) << "\n";

    cout << "Слова с большой буквы: " << capitalizeWords(s) << "\n";
    cout << "Самое длинное слово: " << longestWord(s) << "\n";
}


int myStrlen(const char* str) {
    const char* p = str;
    while (*p != '\0') ++p;
    return static_cast<int>(p - str);
}

bool myStreq(const char* a, const char* b) {
    while (*a != '\0' && *b != '\0') {
        if (*a != *b) return false;
        ++a;
        ++b;
    }
    return *a == *b;
}

void myStrcpy(char* dest, const char* src) {
    while ((*dest++ = *src++) != '\0') {}
}

void myStrcat(char* dest, const char* src) {
    while (*dest != '\0') ++dest;
    while ((*dest++ = *src++) != '\0') {}
}

int countVowelsCStr(const char* str) {
    int count = 0;
    const char* p = str;
    while (*p != '\0') {
        char c = static_cast<char>(tolower(static_cast<unsigned char>(*p)));
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
            c == 'а' || c == 'е' || c == 'ё' || c == 'и' || c == 'о' ||
            c == 'у' || c == 'ы' || c == 'э' || c == 'ю' || c == 'я') {
            ++count;
        }
        ++p;
    }
    return count;
}

void toUpperCStr(char* str) {
    char* p = str;
    while (*p != '\0') {
        *p = static_cast<char>(toupper(static_cast<unsigned char>(*p)));
        ++p;
    }
}

void task6() {
    cout << "\n--- Задача 6. Строки C-style ---\n";
    string s1 = readLine("Введите первую строку: ");
    string s2 = readLine("Введите вторую строку: ");

    size_t cap1 = s1.size() + s2.size() + 2;
    char* a = new char[cap1];
    char* b = new char[s2.size() + 1];
    char* copy = new char[s1.size() + 1];
    char* concat = new char[cap1];
    char* upper = new char[s1.size() + 1];

    myStrcpy(a, s1.c_str());
    myStrcpy(b, s2.c_str());

    cout << "Длина \"" << a << "\": " << myStrlen(a) << "\n";
    cout << "Равны ли \"" << a << "\" и \"" << b << "\": "
        << (myStreq(a, b) ? "да" : "нет") << "\n";

    myStrcpy(copy, a);
    cout << "Копия: " << copy << "\n";

    myStrcpy(concat, a);
    myStrcat(concat, b);
    cout << "Конкатенация: " << concat << "\n";

    cout << "Гласных в \"" << a << "\": " << countVowelsCStr(a) << "\n";

    myStrcpy(upper, a);
    toUpperCStr(upper);
    cout << "В верхнем регистре: " << upper << "\n";

    delete[] a;
    delete[] b;
    delete[] copy;
    delete[] concat;
    delete[] upper;
}


void fillMatrixRandom(int matrix[][100], int rows, int cols, int minVal = 1, int maxVal = 100) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            matrix[i][j] = rand() % (maxVal - minVal + 1) + minVal;
        }
    }
}

void printMatrix(int matrix[][100], int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cout.width(4);
            cout << matrix[i][j];
        }
        cout << "\n";
    }
    cout.width(0);
}

void findValue(int matrix[][100], int rows, int cols, int value,
    int& count, int& firstRow, int& firstCol) {
    count = 0;
    firstRow = -1;
    firstCol = -1;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == value) {
                ++count;
                if (firstRow == -1) {
                    firstRow = i;
                    firstCol = j;
                }
            }
        }
    }
}

void replaceValue(int matrix[][100], int rows, int cols, int from, int to) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == from) matrix[i][j] = to;
        }
    }
}

void task7() {
    cout << "\n--- Задача 7. Матрица: поиск и замена ---\n";
    int rows = readInt("Введите количество строк (1..50): ", 1, 50);
    int cols = readInt("Введите количество столбцов (1..100): ", 1, 100);

    static int matrix[100][100];
    fillMatrixRandom(matrix, rows, cols, 1, 100);

    cout << "Исходная матрица:\n";
    printMatrix(matrix, rows, cols);

    int value = readInt("Введите число для поиска (1..100): ", 1, 100);
    int count, fr, fc;
    findValue(matrix, rows, cols, value, count, fr, fc);
    cout << "Найдено вхождений: " << count << "\n";
    if (count > 0) {
        cout << "Первое вхождение: строка " << fr + 1 << ", столбец " << fc + 1 << "\n";
    }
    else {
        cout << "Первое вхождение: не найдено\n";
    }

    int from = readInt("Какое число заменить (1..100): ", 1, 100);
    int to = readInt("На какое число заменить (1..100): ", 1, 100);
    replaceValue(matrix, rows, cols, from, to);

    cout << "Матрица после замены:\n";
    printMatrix(matrix, rows, cols);
}


int sumMainDiagonal(int matrix[][100], int rows, int cols) {
    int n = (rows < cols) ? rows : cols;
    int sum = 0;
    for (int i = 0; i < n; ++i) sum += matrix[i][i];
    return sum;
}

int sumSecondaryDiagonal(int matrix[][100], int rows, int cols) {
    int n = (rows < cols) ? rows : cols;
    int sum = 0;
    for (int i = 0; i < n; ++i) sum += matrix[i][cols - 1 - i];
    return sum;
}

int sumAboveMain(int matrix[][100], int rows, int cols) {
    int sum = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = i + 1; j < cols; ++j) sum += matrix[i][j];
    }
    return sum;
}

int sumBelowMain(int matrix[][100], int rows, int cols) {
    int sum = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < i && j < cols; ++j) sum += matrix[i][j];
    }
    return sum;
}

void printDiagonals(int matrix[][100], int rows, int cols) {
    int n = (rows < cols) ? rows : cols;

    cout << "Главная диагональ: ";
    for (int i = 0; i < n; ++i) cout << matrix[i][i] << " ";
    cout << "\n";

    cout << "Побочная диагональ: ";
    for (int i = 0; i < n; ++i) cout << matrix[i][cols - 1 - i] << " ";
    cout << "\n";
}

void task8() {
    cout << "\n--- Задача 8. Матрица: диагонали ---\n";
    int rows = readInt("Введите количество строк (1..50): ", 1, 50);
    int cols = readInt("Введите количество столбцов (1..100): ", 1, 100);

    static int matrix[100][100];
    fillMatrixRandom(matrix, rows, cols, 1, 100);

    cout << "Матрица:\n";
    printMatrix(matrix, rows, cols);

    cout << "Сумма главной диагонали: " << sumMainDiagonal(matrix, rows, cols) << "\n";
    cout << "Сумма побочной диагонали: " << sumSecondaryDiagonal(matrix, rows, cols) << "\n";
    cout << "Сумма выше главной диагонали: " << sumAboveMain(matrix, rows, cols) << "\n";
    cout << "Сумма ниже главной диагонали: " << sumBelowMain(matrix, rows, cols) << "\n";

    printDiagonals(matrix, rows, cols);
}


void runTask(int choice) {
    switch (choice) {
    case 1: task1(); break;
    case 2: task2(); break;
    case 3: task3(); break;
    case 4: task4(); break;
    case 5: task5(); break;
    case 6: task6(); break;
    case 7: task7(); break;
    case 8: task8(); break;
    }
}

void printMenu() {
    cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\n";
    cout << "1. Задача 1. Подсчёт цифр и разрядов числа\n";
    cout << "2. Задача 2. Ёлочка из символов\n";
    cout << "3. Задача 3. Массив: чётные и нечётные\n";
    cout << "4. Задача 4. Сдвиг массива\n";
    cout << "5. Задача 5. Строка: подсчёт и замена\n";
    cout << "6. Задача 6. Строки C-style: указатели и арифметика\n";
    cout << "7. Задача 7. Матрица: поиск и замена\n";
    cout << "8. Задача 8. Матрица: диагонали\n";
    cout << "0. Выход\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    

    while (true) {
        printMenu();
        int choice = readInt("Выберите задачу: ", 0, 8);
        if (choice == 0) {
            cout << "Выход из программы.\n";
            break;
        }

        bool again = true;
        while (again) {
            runTask(choice);
            cout << "\nЗадача завершена.\n";
            cout << "1. Выполнить задачу еще раз\n";
            cout << "2. Вернуться в главное меню\n";
            int action = readInt("Выберите действие: ", 1, 2);
            again = (action == 1);
        }
    }
    return 0;
}
