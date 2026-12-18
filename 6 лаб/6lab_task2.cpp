#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
using namespace std;
 
int main()
{
    setlocale(LC_ALL, "Russian");
 
    ifstream fin("lr4_in.txt");
    ofstream fout("lr4_out.txt");
 
    if (!fin || !fout)
    {
        cout << "Ошибка открытия файла" << endl;
        return 1;
    }
 
    int n;
    if (!(fin >> n) || n <= 0)
    {
        fout << "Ошибка чтения размера массива" << endl;
        fin.close();
        fout.close();
        return 1;
    }
 
    vector<double> a(n);
    for (int i = 0; i < n; ++i)
        fin >> a[i];
 
    fout << "Исходный массив:" << endl;
    for (int i = 0; i < n; ++i)
        fout << fixed << setprecision(3) << a[i] << " ";
    fout << endl;
 
    double product = 1.0;
    bool hasNeg = false;
    for (int i = 0; i < n; ++i)
    {
        if (a[i] < 0.0)
        {
            product *= a[i];
            hasNeg = true;
        }
    }
    if (!hasNeg) product = 0.0;
 
    int imax = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[imax]) imax = i;
 
    double sumPos = 0.0;
    for (int i = 0; i < imax; ++i)
        if (a[i] > 0.0) sumPos += a[i];
 
    fout << "Произведение отрицательных элементов: "
         << setprecision(6) << product << endl;
    fout << "Сумма положительных элементов до максимального: "
         << setprecision(6) << sumPos << endl;
 
    for (int i = 0; i < n / 2; ++i)
    {
        double t = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = t;
    }
 
    fout << "Массив после обращения порядка:" << endl;
    for (int i = 0; i < n; ++i)
        fout << fixed << setprecision(3) << a[i] << " ";
    fout << endl;
 
    fin.close();
    fout.close();
    cout << "Результат записан в lr4_out.txt" << endl;
    return 0;
}