#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
 
int main()
{
    setlocale(LC_ALL, "Russian");
 
    ifstream fin("lr1_in.txt");
    ofstream fout("lr1_out.txt");
 
    if (!fin || !fout)
    {
        cout << "Ошибка открытия файла" << endl;
        return 1;
    }
 
    double a;
    if (!(fin >> a))
    {
        fout << "Ошибка чтения входных данных" << endl;
        fin.close();
        fout.close();
        return 1;
    }
 
    if (a == 0.0 || a == -2.0 || a == 2.0)
    {
        fout << "Значение a вне области допустимых значений (a != 0, -2, 2)" << endl;
        cout << "Значение a вне ОДЗ" << endl;
        fin.close();
        fout.close();
        return 1;
    }
 
    double z1 = ((1 + a + a * a) / (2 * a + a * a) + 2 -
                 (1 - a + a * a) / (2 * a - a * a)) * (5 - 2 * a * a);
    double z2 = (4 - a) / 2.0;
 
    fout << fixed << setprecision(6);
    fout << "a  = " << a << endl;
    fout << "z1 = " << z1 << endl;
    fout << "z2 = " << z2 << endl;
 
    fin.close();
    fout.close();
    cout << "Результат записан в lr1_out.txt" << endl;
    return 0;
}