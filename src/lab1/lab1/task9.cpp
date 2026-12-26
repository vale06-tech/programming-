#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int M = 1;
    while (M <= 12) {
        double R = 10000;   // посто€нна€ сумма расходов
        cout << "ћес€ц " << M << ": расходы " << R << " руб." << endl;
        M++;
    }
    return 0;
}