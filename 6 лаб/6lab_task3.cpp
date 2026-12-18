#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
using namespace std;
 
using Matrix = vector<vector<int>>;
 
void printMatrix(ofstream& fout, const Matrix& a)
{
    fout << "Матрица:" << endl;
    for (size_t i = 0; i < a.size(); ++i)
    {
        for (size_t j = 0; j < a[i].size(); ++j)
            fout << setw(5) << a[i][j];
        fout << endl;
    }
}
 
void countNegInZeroRows(ofstream& fout, const Matrix& a)
{
    fout << endl << "Отрицательные элементы в строках, содержащих нуль:" << endl;
    bool anyRow = false;
    for (size_t i = 0; i < a.size(); ++i)
    {
        bool hasZero = false;
        int negCount = 0;
        for (size_t j = 0; j < a[i].size(); ++j)
        {
            if (a[i][j] == 0) hasZero = true;
            if (a[i][j] < 0) ++negCount;
        }
        if (hasZero)
        {
            fout << "  Строка " << i + 1 << ": " << negCount
                 << " отрицательных элементов" << endl;
            anyRow = true;
        }
    }
    if (!anyRow)
        fout << "  Строк с нулевыми элементами нет" << endl;
}
 
void findSaddlePoints(ofstream& fout, const Matrix& a)
{
    fout << endl << "Седловые точки (минимум в строке и максимум в столбце):" << endl;
    bool found = false;
    for (size_t i = 0; i < a.size(); ++i)
    {
        int rowMin = a[i][0];
        for (size_t j = 1; j < a[i].size(); ++j)
            if (a[i][j] < rowMin) rowMin = a[i][j];
 
        for (size_t j = 0; j < a[i].size(); ++j)
        {
            if (a[i][j] != rowMin) continue;
            bool isMaxInCol = true;
            for (size_t k = 0; k < a.size(); ++k)
                if (a[k][j] > a[i][j]) isMaxInCol = false;
            if (isMaxInCol)
            {
                fout << "  Строка " << i + 1 << ", столбец " << j + 1
                     << " (значение " << a[i][j] << ")" << endl;
                found = true;
            }
        }
    }
    if (!found)
        fout << "  Седловых точек нет" << endl;
}
 
int main()
{
    setlocale(LC_ALL, "Russian");
 
    ifstream fin("lr5_in.txt");
    ofstream fout("lr5_out.txt");
 
    if (!fin || !fout)
    {
        cout << "Ошибка открытия файла" << endl;
        return 1;
    }
 
    int n, m;
    if (!(fin >> n >> m) || n <= 0 || m <= 0)
    {
        fout << "Ошибка чтения размеров матрицы" << endl;
        fin.close();
        fout.close();
        return 1;
    }
 
    Matrix a(n, vector<int>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            fin >> a[i][j];
 
    printMatrix(fout, a);
    countNegInZeroRows(fout, a);
    findSaddlePoints(fout, a);
 
    fin.close();
    fout.close();
    cout << "Результат записан в lr5_out.txt" << endl;
    return 0;
}