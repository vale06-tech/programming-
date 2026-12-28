#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int x = 5;
    int result = ++x + x++;
    cout << "Результат выражения ++x + x++: " << result << endl;
    cout << "Окончательное значение x: " << x << endl;
    return 0;
}