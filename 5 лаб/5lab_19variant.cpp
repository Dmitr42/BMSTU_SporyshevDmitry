#include <iostream>
#include <iomanip>
#include <random>
#include <vector>
using namespace std;
 
using Matrix = vector<vector<int>>;
 
Matrix fillMatrix(int n, int m, int minVal, int maxVal)
{
    Matrix a(n, vector<int>(m));
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(minVal, maxVal);
 
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            a[i][j] = dist(gen);
    return a;
}
 
void printMatrix(const Matrix& a)
{
    for (size_t i = 0; i < a.size(); ++i)
    {
        for (size_t j = 0; j < a[i].size(); ++j)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
}
 
void countNegInZeroRows(const Matrix& a)
{
    cout << endl << "1) Отрицательные элементы в строках, содержащих нуль:" << endl;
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
            cout << "  Строка " << i + 1 << ": " << negCount
                 << " отрицательных элементов" << endl;
            anyRow = true;
        }
    }
    if (!anyRow)
        cout << "  Строк с нулевыми элементами нет" << endl;
}
 
void findSaddlePoints(const Matrix& a)
{
    cout << endl << "2) Седловые точки (минимум в строке и максимум в столбце):" << endl;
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
                cout << "  Строка " << i + 1 << ", столбец " << j + 1
                     << " (значение " << a[i][j] << ")" << endl;
                found = true;
            }
        }
    }
    if (!found)
        cout << "  Седловых точек нет" << endl;
}
 
int main()
{
    setlocale(LC_ALL, "Russian");
 
    cout << "Лабораторная работа 5. Двумерные массивы и функции (вариант 19)" << endl;
    cout << "1) количество отрицательных элементов в строках, содержащих нуль;" << endl;
    cout << "2) номера строк и столбцов всех седловых точек." << endl << endl;
 
    int n, m;
    cout << "Введите число строк и столбцов матрицы (N M): ";
    cin >> n >> m;
    if (n < 1 || m < 1)
    {
        cout << "Ошибка: размеры матрицы должны быть положительными." << endl;
        return 1;
    }
 
    Matrix a = fillMatrix(n, m, -4, 4);
 
    cout << endl << "Матрица:" << endl;
    printMatrix(a);
 
    countNegInZeroRows(a);
    findSaddlePoints(a);
 
    return 0;
}
