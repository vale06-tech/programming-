#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double S;
    cout << "Введите сумму покупки: ";
    cin >> S;   // например, 1200

    if (S > 1000)
        S = S * 0.9;
    else if (S > 500)
        S = S * 0.95;
    else
        cout << "Скидка не применяется" << endl;

    cout << "Итоговая сумма к оплате: " << S << endl;
    return 0;
}