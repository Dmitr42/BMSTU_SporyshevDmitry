#include <iostream>
#include <cmath>

using namespace std;

int main() {
    cout << "Задание 1, функция 1. Вариант 19" << endl;
    cout << "Введите значение параметра a: ";
    
    long double a, z1;

    cin >> a;
    z1 = ((1 + a + a * a) / (2 * a + a * a) + 2 - (1 - a + a * a) / (2 * a - a * a)) * (5 - 2 * a * a);
    cout << "Результат работы программы: " << z1 << endl;
    cout << "Задание 1, функция 2. Вариант 19" << endl;
    cout << "Введите значение параметра a: ";

    long double a2, z2;

    cin >> a2;
    z2 = (4 - a2 * a2) / 2;
    cout << "Результат работы программы: " << z2 << endl;

    return 0;
}