#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double Money, Price;
    int Qty;
    cout << "Введите сумму денег: ";
    cin >> Money;   // 200
    cout << "Введите цену одного яблока: ";
    cin >> Price;   // 30
    cout << "Введите количество яблок: ";
    cin >> Qty;     // 5

    double Cost = Price * Qty;

    if (Money >= Cost)
        cout << "Можно купить яблоки" << endl;
    else
        cout << "Денег недостаточно" << endl;

    return 0;
}