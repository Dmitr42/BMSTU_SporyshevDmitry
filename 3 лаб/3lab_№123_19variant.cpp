#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0)); 

    cout << "Лабораторная работа 3. Вариант 19." << endl << endl;

    
    cout << "---- Задание 1.----" << endl;
    double xs, xe, dx;
    cout << "Введите Xнач, Xкон и шаг dx: ";
    cin >> xs >> xe >> dx;

    cout << "   x          y" << endl;
    double x = xs;
    while (x <= xe + dx / 2.0) {
        double y;
        bool ok = true;

        if (x >= -3.0 && x < -1.0) {
            y = -x - 1.0;
        } else if (x >= -1.0 && x < 1.0) {
            y = 0.0;
        } else if (x >= 1.0 && x < 5.0) {
            y = sqrt(4.0 - (x - 3.0) * (x - 3.0));
        } else if (x >= 5.0 && x <= 7.0) {
            y = -x / 2.0 + 2.5;
        } else {
            ok = false;
        }

        cout << setw(6) << fixed << setprecision(2) << x << "  ";
        if (ok == true) {
            cout << setw(10) << setprecision(6) << y << endl;
        } else {
            cout << "не определена" << endl;
        }

        x = x + dx;
    }

    
    cout << endl << "---- Задание 2. ----" << endl;
    double r;
    cout << "Введите радиус R (> 0): ";
    cin >> r;

    int hits = 0;
    for (int i = 1; i <= 10; i++) {
        
        double px = ((double)rand() / RAND_MAX) * (5.0 * r) - 2.5 * r;
        double py = ((double)rand() / RAND_MAX) * (5.0 * r) - 2.5 * r;

        bool hit = false;
        if (r > 0) {
            bool inFirst = (px >= 0 && px <= 2 * r && py >= 0 && py <= 2 * r && px * px + py * py >= r * r);
            bool inThird = (px <= 0 && py <= 0 && px + py >= -2 * r);
            if (inFirst || inThird) {
                hit = true;
            }
        }

        if (hit == true) {
            hits++;
        }

        cout << "Выстрел " << i << ": точка (" << fixed << setprecision(3)
             << setw(6) << px << ", " << setw(6) << py << ") - ";
        if (hit == true) {
            cout << "попадание" << endl;
        } else {
            cout << "промах" << endl;
        }
    }
    cout << "Всего попаданий: " << hits << " из 10" << endl;

    
    cout << endl << "---- Задание 3.----" << endl;
    double xStart, xEnd, xStep, eps;
    cout << "Введите Xнач, Xкон, шаг dx и точность eps (|x| < 1): ";
    cin >> xStart >> xEnd >> xStep >> eps;

    cout << "   x       arcsin(x)   asin(x)    членов" << endl;
    cout << "------------------------------------------" << endl;

    x = xStart;
    while (x <= xEnd + xStep / 2.0) {
        if (fabs(x) >= 1.0) {
            cout << setw(6) << fixed << setprecision(2) << x
                 << "   не определена (требуется |x| < 1)" << endl;
        } else {
            double term = x;
            double sum = 0.0;
            int n = 0;

            do {
                sum = sum + term;
                n = n + 1;
                double m = 2.0 * (n - 1) + 1.0;
                term = term * m * m * x * x / ((2.0 * n) * (2.0 * n + 1.0));
            } while (fabs(term) > eps);

            cout << setw(6) << fixed << setprecision(2) << x << "  "
                 << setw(11) << setprecision(6) << sum << "  "
                 << setw(10) << setprecision(6) << asin(x) << "  "
                 << setw(6) << n << endl;
        }
        x = x + xStep;
    }

    return 0;
}
