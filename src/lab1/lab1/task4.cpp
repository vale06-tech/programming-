#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int S;
    cout << "Введите сумму денег: ";
    cin >> S;   // например, 70

    if (S >= 50)
        cout << "Можно купить пирожок" << endl;
    else
        cout << "Денег недостаточно" << endl;

    return 0;
}