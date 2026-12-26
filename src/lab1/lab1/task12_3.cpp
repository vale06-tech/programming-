#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double Price;
    int Qty;
    cout << "¬ведите цену одного €блока: ";
    cin >> Price;   // 30
    cout << "¬ведите количество €блок: ";
    cin >> Qty;     // 5

    double Cost = 0;
    int I = 1;

    while (I <= Qty) {
        Cost += Price;
        cout << "яблоко " << I << ": накопленна€ стоимость " << Cost << endl;
        I++;
    }

    cout << "»тогова€ стоимость: " << Cost << endl;
    return 0;
}