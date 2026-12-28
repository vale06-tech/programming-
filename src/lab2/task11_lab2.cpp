#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double a, b;
    char op;

    cout << "Введите первое число: ";
    cin >> a;
    cout << "Введите оператор (+, -, *, /, %): ";
    cin >> op;
    cout << "Введите второе число: ";
    cin >> b;

    switch (op) {
    case '+':
        cout << "Результат: " << a + b << endl;
        break;
    case '-':
        cout << "Результат: " << a - b << endl;
        break;
    case '*':
        cout << "Результат: " << a * b << endl;
        break;
    case '/':
        if (b == 0)
            cout << "Ошибка: деление на ноль!" << endl;
        else
            cout << "Результат: " << a / b << endl;
        break;
    case '%':
        if (b == 0)
            cout << "Ошибка: деление на ноль!" << endl;
        else
            cout << "Результат: " << (int)a % (int)b << endl;
        break;
    default:
        cout << "Ошибка: неизвестный оператор!" << endl;
    }
    return 0;
}