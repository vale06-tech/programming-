#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int n;
    cout << "Введите число: ";
    cin >> n;

    cout << n << " - четное? " << ((n % 2 == 0) ? "Да." : "Нет.") << endl;
    cout << "Делится на 5? " << ((n % 5 == 0) ? "Да." : "Нет.") << endl;
    cout << "Принадлежит диапазону [10, 50]? "
        << ((n >= 10 && n <= 50) ? "Да." : "Нет.") << endl;

    return 0;
}