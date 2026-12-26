#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int X = 10, Y = 25;
    cout << "До обмена: X = " << X << " Y = " << Y << endl;

    int Z = X;
    X = Y;
    Y = Z;

    cout << "После обмена: X = " << X << " Y = " << Y << endl;
    return 0;
}