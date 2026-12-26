#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int A, B;
    cout << "Введите стоимость первого подарка: ";
    cin >> A;   // 1500
    cout << "Введите стоимость второго подарка: ";
    cin >> B;   // 1200

    if (A > B)
        cout << "Первый подарок дороже" << endl;
    else if (A == B)
        cout << "Стоимости равны" << endl;
    else
        cout << "Второй подарок дороже" << endl;

    return 0;
}