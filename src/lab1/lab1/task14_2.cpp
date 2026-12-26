#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int i = 1;
    cout << "Цикл с постусловием:" << endl;
    do {
        cout << i << endl;
        i++;
    } while (i <= 10);
    return 0;
}