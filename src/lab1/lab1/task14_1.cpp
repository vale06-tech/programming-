#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int i = 1;
    cout << "Цикл с предусловием:" << endl;
    while (i <= 10) {
        cout << i << endl;
        i++;
    }
    return 0;
}