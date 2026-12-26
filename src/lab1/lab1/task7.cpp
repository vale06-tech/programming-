#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double Sc, V;
    cout << "Введите стоимость цели: ";
    cin >> Sc;   // 10000
    cout << "Введите еженедельный взнос: ";
    cin >> V;    // 1500

    double S = 0;
    int k = 0;

    while (S < Sc) {
        k++;
        S += V;
        cout << "Неделя " << k << ": накоплено " << S << endl;
    }

    cout << "Цель достигнута за " << k << " недель(и). Итог: " << S << endl;
    return 0;
}