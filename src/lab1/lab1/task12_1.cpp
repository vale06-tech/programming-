#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double Price;
    int Qty;
    cout << "Введите цену одного яблока: ";
    cin >> Price;   // 30
    cout << "Введите количество яблок: ";
    cin >> Qty;     // 5

    double Cost = Price * Qty;
    cout << "Стоимость покупки: " << Cost << endl;
    return 0;
}