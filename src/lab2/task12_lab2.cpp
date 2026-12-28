#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    long long totalSeconds;
    cout << "Введите количество секунд: ";
    cin >> totalSeconds;

    long long days = totalSeconds / 86400;
    long long remainder = totalSeconds % 86400;

    long long hours = remainder / 3600;
    remainder %= 3600;

    long long minutes = remainder / 60;
    long long seconds = remainder % 60;

    cout << days << ":"
        << (hours < 10 ? "0" : "") << hours << ":"
        << (minutes < 10 ? "0" : "") << minutes << ":"
        << (seconds < 10 ? "0" : "") << seconds << endl;

    return 0;
}