#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    cout << "Введите значение аргумента x: ";
    double x;
    cin >> x;

    double y;
    if (x >= -3 && x < -1)
        y = -x - 1;
    else if (x >= -1 && x < 1)
        y = 0;
    else if (x >= 1 && x < 5)
        y = sqrt(4 - (x - 3) * (x - 3));
    else if (x >= 5 && x <= 7)
        y = -x / 2.0 + 2.5;
    else {
        cout << "Функция не определена при x = " << x << endl;
        cout << "(область определения: [-3; 7])" << endl;
        return 0;
    }

    cout << fixed << setprecision(2) << "x = " << x
         << setprecision(4) << "   y = " << y << endl;
    return 0;
}