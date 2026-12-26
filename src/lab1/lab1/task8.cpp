#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double Max = 0, Sum = 0, C;
    int K = 0;

    while (true) {
        cout << "Введите стоимость товара (0 — конец ввода): ";
        cin >> C;
        if (C == 0) break;
        Sum += C;
        K++;
        if (C > Max) Max = C;
    }

    if (K > 0) {
        double Avg = Sum / K;
        cout << "Максимальная стоимость: " << Max << endl;
        cout << "Средняя стоимость: " << Avg << endl;
    }
    else {
        cout << "Нет данных" << endl;
    }

    return 0;
}