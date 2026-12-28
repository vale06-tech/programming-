#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    int num = rand() % 100;
    cout << "Случайное число: " << num << endl;

    
    cout << "1. Двузначное? " << ((num >= 10 && num <= 99) ? "Да." : "Нет.") << endl;


    cout << "2. Кратно одновременно 3 и 5? "
        << ((num % 3 == 0 && num % 5 == 0) ? "Да." : "Нет.") << endl;

    int tens = num / 10;
    int units = num % 10;
    int sumDigits = tens + units;
    cout << "3. Счастливое (сумма цифр = 7 или 13)? "
        << ((sumDigits == 7 || sumDigits == 13) ? "Да." : "Нет.") << endl;

    return 0;
}