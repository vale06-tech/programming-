#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double R, Min;
    int Day;

    cout << "¬ведите расходы за день 1: ";
    cin >> R;
    Min = R;
    Day = 1;

    for (int D = 2; D <= 7; D++) {
        cout << "¬ведите расходы за день " << D << ": ";
        cin >> R;
        if (R < Min) {
            Min = R;
            Day = D;
        }
    }

    cout << "ƒень с наименьшими расходами: " << Day
        << ", сумма: " << Min << endl;
    return 0;
}