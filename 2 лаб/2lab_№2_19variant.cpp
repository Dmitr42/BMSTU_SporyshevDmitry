#include <iostream>

using namespace std;

int main() {
    double r, x, y;
    cout << "Введите R, X и Y: ";
    cin >> r >> x >> y;

    if (r > 0 &&
        ((x >= 0 && x <= 2 * r && y >= 0 && y <= 2 * r &&
          x * x + y * y >= r * r) ||
         (x <= 0 && y <= 0 && x + y >= -2 * r)))
        cout << "попадает" << endl;
    else
        cout << "не попадает" << endl;

    return 0;
}