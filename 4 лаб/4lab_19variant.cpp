#include <iostream>
#include <iomanip>
#include <random>
using namespace std;
 
int main()
{
    setlocale(LC_ALL, "Russian");
 
    cout << "Лабораторная работа 4. Одномерные массивы (вариант 19)" << endl;
    cout << "1) произведение отрицательных элементов;" << endl;
    cout << "2) сумма положительных элементов, расположенных до максимального;" << endl;
    cout << "3) изменить порядок следования элементов на обратный." << endl << endl;
 
    const int N = 10;
    double a[N];
 
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(-5.0, 5.0);
 
    for (int i = 0; i < N; ++i)
        a[i] = dist(gen);
 
    cout << "Исходный массив:" << endl;
    for (int i = 0; i < N; ++i)
        cout << fixed << setprecision(3) << a[i] << " ";
    cout << endl;
 
    double product = 1.0;
    bool hasNeg = false;
    for (int i = 0; i < N; ++i)
    {
        if (a[i] < 0.0)
        {
            product *= a[i];
            hasNeg = true;
        }
    }
    if (!hasNeg) product = 0.0;
 
    int imax = 0;
    for (int i = 1; i < N; ++i)
        if (a[i] > a[imax]) imax = i;
 
    double sumPos = 0.0;
    for (int i = 0; i < imax; ++i)
        if (a[i] > 0.0) sumPos += a[i];
 
    cout << "1) Произведение отрицательных элементов: "
         << setprecision(6) << product << endl;
    cout << "2) Сумма положительных элементов до максимального: "
         << setprecision(6) << sumPos << endl;
 
    for (int i = 0; i < N / 2; ++i)
    {
        double t = a[i];
        a[i] = a[N - 1 - i];
        a[N - 1 - i] = t;
    }
 
    cout << "3) Массив после обращения порядка:" << endl;
    for (int i = 0; i < N; ++i)
        cout << fixed << setprecision(3) << a[i] << " ";
    cout << endl;
 
    return 0;
}
