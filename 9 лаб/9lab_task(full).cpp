#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include <random>
#include <fstream>
#include <clocale>
 
template <typename T>
void selectionSort(T a[], int n)
{
    for (int i = 0; i < n - 1; ++i)
    {
        int k = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[k]) k = j;
        if (k != i)
        {
            T t = a[i]; a[i] = a[k]; a[k] = t;
        }
    }
}
 
template <typename T>
void bubbleSort(T a[], int n)
{
    for (int i = 0; i < n - 1; ++i)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j)
            if (a[j + 1] < a[j])
            {
                T t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
                swapped = true;
            }
        if (!swapped) break;
    }
}
 
template <typename T>
void insertionSort(T a[], int n)
{
    for (int i = 1; i < n; ++i)
    {
        T key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}
 
template <typename T>
void gnomeSort(T a[], int n)
{
    int i = 0;
    while (i < n)
    {
        if (i == 0 || a[i - 1] <= a[i])
            ++i;
        else
        {
            T t = a[i]; a[i] = a[i - 1]; a[i - 1] = t;
            --i;
        }
    }
}
 
template <typename T>
bool isSorted(const T a[], int n)
{
    for (int i = 0; i < n - 1; ++i)
        if (a[i] > a[i + 1])
            return false;
    return true;
}
 
template <typename T>
void printArray(const T a[], int n)
{
    for (int i = 0; i < n; ++i)
        std::cout << a[i] << ' ';
    std::cout << '\n';
}
 
int main()
{
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
    std::cout << "Лабораторная работа N9. Вариант 7.\n";
 
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> distInt(-100, 100);
 
    std::cout << "\n===== Часть 1. Сортировка массива int =====\n";
    const int N = 15;
    int a[N], a1[N], a2[N], a3[N];
    for (int i = 0; i < N; ++i) a[i] = distInt(gen);
    for (int i = 0; i < N; ++i) a1[i] = a2[i] = a3[i] = a[i];
 
    std::cout << "Исходный массив:   "; printArray(a, N);
    selectionSort(a1, N);
    bubbleSort(a2, N);
    insertionSort(a3, N);
    std::cout << "Выбором:           "; printArray(a1, N);
    std::cout << "Пузырьком:         "; printArray(a2, N);
    std::cout << "Вставками:         "; printArray(a3, N);
    std::cout << "Проверка isSorted: " << (isSorted(a3, N) ? "ok" : "FAIL") << "\n";
 
    std::cout << "\n===== Часть 2. Сортировка массива double =====\n";
    std::uniform_real_distribution<double> distDbl(-10.0, 10.0);
    double d[N], d1[N];
    for (int i = 0; i < N; ++i) d[i] = d1[i] = distDbl(gen);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Исходный массив:   "; printArray(d, N);
    insertionSort(d1, N);
    std::cout << "Вставками:         "; printArray(d1, N);
    std::cout << std::defaultfloat;
 
    std::cout << "\n===== Вариант 7. Гномья сортировка =====\n";
    int g[N], g0[N];
    for (int i = 0; i < N; ++i) g[i] = g0[i] = distInt(gen);
    std::cout << "Исходный массив:   "; printArray(g0, N);
    gnomeSort(g, N);
    std::cout << "Гномьей сортировкой: "; printArray(g, N);
    std::cout << "Проверка isSorted: " << (isSorted(g, N) ? "ok" : "FAIL") << "\n";
 
    std::cout << "\n===== Часть 4. Ввод массива из файла =====\n";
    std::ifstream fin("sort_in.txt");
    if (fin.is_open())
    {
        int n = 0;
        fin >> n;
        int* fileArr = new int[n];
        for (int i = 0; i < n; ++i) fin >> fileArr[i];
        fin.close();
 
        std::cout << "Прочитано " << n << " элементов: ";
        printArray(fileArr, n);
        selectionSort(fileArr, n);
        std::cout << "После сортировки выбором: ";
        printArray(fileArr, n);
        delete[] fileArr;
    }
    else
        std::cout << "(файл sort_in.txt не найден — пропускаем)\n";
 
    std::cout << "\n===== Часть 5. Замер времени (мс, массив int) =====\n";
    const int sizes[] = {1000, 5000, 20000, 50000};
    std::cout << std::left << std::setw(9) << " N"
              << std::setw(14) << "Выбором"
              << std::setw(14) << "Пузырьком"
              << std::setw(14) << "Вставками"
              << std::setw(14) << "Гномьей" << "\n";
    std::cout << std::fixed << std::setprecision(3);
 
    for (int idx = 0; idx < 4; ++idx)
    {
        int n = sizes[idx];
        int* src = new int[n];
        int* tmp = new int[n];
        for (int i = 0; i < n; ++i) src[i] = distInt(gen);
 
        auto run = [&](void (*sortFn)(int*, int)) -> double
        {
            double total = 0.0;
            for (int r = 0; r < 5; ++r)
            {
                for (int i = 0; i < n; ++i) tmp[i] = src[i];
                auto t1 = std::chrono::steady_clock::now();
                sortFn(tmp, n);
                auto t2 = std::chrono::steady_clock::now();
                total += std::chrono::duration<double, std::milli>(t2 - t1).count();
            }
            return total / 5.0;
        };
 
        double msSel = run(selectionSort<int>);
        double msBub = run(bubbleSort<int>);
        double msIns = run(insertionSort<int>);
        double msGno = run(gnomeSort<int>);
 
        std::cout << std::setw(9) << n
                  << std::setw(14) << msSel
                  << std::setw(14) << msBub
                  << std::setw(14) << msIns
                  << std::setw(14) << msGno << "\n";
 
        delete[] src;
        delete[] tmp;
    }
 
    std::cout << "\n===== Часть 6. Почти отсортированный массив (1% перестановок) =====\n";
    {
        const int n = 20000;
        int* src = new int[n];
        int* tmp = new int[n];
        for (int i = 0; i < n; ++i) src[i] = i;
 
        std::uniform_int_distribution<int> idxDist(0, n - 1);
        int swaps = n / 100;
        for (int s = 0; s < swaps; ++s)
        {
            int p = idxDist(gen), q = idxDist(gen);
            int t = src[p]; src[p] = src[q]; src[q] = t;
        }
 
        auto run = [&](void (*sortFn)(int*, int)) -> double
        {
            for (int i = 0; i < n; ++i) tmp[i] = src[i];
            auto t1 = std::chrono::steady_clock::now();
            sortFn(tmp, n);
            auto t2 = std::chrono::steady_clock::now();
            return std::chrono::duration<double, std::milli>(t2 - t1).count();
        };
 
        std::cout << "Выбором:    " << run(selectionSort<int>) << " мс\n";
        std::cout << "Пузырьком:  " << run(bubbleSort<int>) << " мс\n";
        std::cout << "Вставками:  " << run(insertionSort<int>) << " мс\n";
        std::cout << "Гномьей:    " << run(gnomeSort<int>) << " мс\n";
 
        delete[] src;
        delete[] tmp;
    }
 
    return 0;
}
