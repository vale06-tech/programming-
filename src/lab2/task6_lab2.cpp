#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int number;
    cout << "Введите число: ";
    cin >> number;
    int tens = number / 10;
    int units = number % 10;
    cout << "В числе " << number << ": десятков - " << tens
        << ", единиц - " << units << "." << endl;
    return 0;
}