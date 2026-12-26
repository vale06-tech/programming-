#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int price = 30;
    int count = 5;
    int cost = price * count;
    cout << "Стоимость покупки: " << cost << endl;
    return 0;
}