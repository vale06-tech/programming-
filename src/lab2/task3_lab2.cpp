#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int a = 15, b = 25;
    cout << "a = " << a << ", b = " << b << endl;

    int temp = a;
    a = b;
    b = temp;

    cout << "a = " << a << ", b = " << b << endl;
    return 0;
}