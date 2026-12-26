#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double Balance, Limit, Op;
    cout << "¬ведите начальный баланс: ";
    cin >> Balance;   // 5000
    cout << "¬ведите лимит (например, 1000): ";
    cin >> Limit;     // 1000

    while (true) {
        cout << "¬ведите операцию (0 Ч выход): ";
        cin >> Op;
        if (Op == 0) break;

        Balance += Op;
        cout << "“екущий баланс: " << Balance << endl;

        if (Balance < -Limit)
            cout << "Ћимит превышен" << endl;
    }

    return 0;
}