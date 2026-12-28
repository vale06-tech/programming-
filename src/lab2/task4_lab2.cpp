#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double length, width;
    cout << "¬ведите длину: ";
    cin >> length;
    cout << "¬ведите ширину: ";
    cin >> width;
    cout << "ѕлощадь пр€моугольника: " << length * width << endl;
    return 0;
}