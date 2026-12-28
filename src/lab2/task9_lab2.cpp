#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    bool a = true, b = false, c = true;
    bool result = ((a && !b) || (c && !a)) && (b || !c);
    cout << "Результат: " << result << endl;
    return 0;
}