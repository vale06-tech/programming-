#include <iostream>
#include <cmath>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double a, b, c;
    cout << "Введите a: ";
    cin >> a;   // 1
    cout << "Введите b: ";
    cin >> b;   // -4
    cout << "Введите c: ";
    cin >> c;   // 3

    double D = b * b - 4 * a * c;
    cout << "Дискриминант D = " << D << endl;

    if (D > 0) {
        double x1 = (-b + sqrt(D)) / (2 * a);
        double x2 = (-b - sqrt(D)) / (2 * a);
        cout << "Два корня: x1 = " << x1 << " x2 = " << x2 << endl;
    }
    else if (D == 0) {
        double x = -b / (2 * a);
        cout << "Один корень: x = " << x << endl;
    }
    else {
        cout << "Корней нет" << endl;
    }

    return 0;
}