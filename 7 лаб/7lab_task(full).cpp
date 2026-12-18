#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>
#include <utility>
#include <clocale>
 
long long factorial(int n)
{
    if (n < 0) return -1;
    if (n == 0) return 1;
    return n * factorial(n - 1);
}
 
int digitSum(long long n)
{
    if (n < 0) n = -n;
    if (n < 10) return static_cast<int>(n);
    return static_cast<int>(n % 10) + digitSum(n / 10);
}
 
int hanoi(int n, int from, int to, int aux)
{
    if (n == 1)
    {
        std::cout << "  " << from << " -> " << to << "\n";
        return 1;
    }
    int moves = hanoi(n - 1, from, aux, to);
    std::cout << "  " << from << " -> " << to << "\n";
    ++moves;
    moves += hanoi(n - 1, aux, to, from);
    return moves;
}
 
int partition(int a[], int low, int high)
{
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; ++j)
        if (a[j] <= pivot)
        {
            ++i;
            std::swap(a[i], a[j]);
        }
    std::swap(a[i + 1], a[high]);
    return i + 1;
}
 
void quicksort(int a[], int low, int high)
{
    if (low < high)
    {
        int p = partition(a, low, high);
        quicksort(a, low, p - 1);
        quicksort(a, p + 1, high);
    }
}
 
void selectionSort(int a[], int n)
{
    for (int i = 0; i < n - 1; ++i)
    {
        int k = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[k]) k = j;
        if (k != i) std::swap(a[i], a[k]);
    }
}
 
int strLen(const char s[])
{
    int len = 0;
    while (s[len] != '\0') ++len;
    return len;
}
 
void permute(char s[], int left, int right, int& count)
{
    if (left == right)
    {
        std::cout << "  " << s << "\n";
        ++count;
        return;
    }
    for (int i = left; i <= right; ++i)
    {
        std::swap(s[left], s[i]);
        permute(s, left + 1, right, count);
        std::swap(s[left], s[i]);
    }
}
 
long long fibNaive(int n)
{
    if (n <= 1) return n;
    return fibNaive(n - 1) + fibNaive(n - 2);
}
 
long long fibMemo(int n, long long memo[])
{
    if (n <= 1) return n;
    if (memo[n] != 0) return memo[n];
    memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    return memo[n];
}
 
bool isSortedRec(const int a[], int n)
{
    if (n <= 1) return true;
    if (a[n - 2] > a[n - 1]) return false;
    return isSortedRec(a, n - 1);
}
 
int binarySearchRec(const int a[], int low, int high, int key)
{
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (a[mid] == key) return mid;
    if (a[mid] > key) return binarySearchRec(a, low, mid - 1, key);
    return binarySearchRec(a, mid + 1, high, key);
}
 
int main()
{
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
    std::cout << "Лабораторная работа N8. Вариант 7.\n\n";
 
    std::cout << "===== Задание 1. Факториал и сумма цифр =====\n";
    int n;
    std::cout << "Введите n (0..20) для факториала: ";
    std::cin >> n;
    std::cout << n << "! = " << factorial(n) << "\n";
 
    long long num;
    std::cout << "Введите натуральное число: ";
    std::cin >> num;
    std::cout << "Сумма цифр числа " << num << " = " << digitSum(num) << "\n";
 
    std::cout << "\n===== Задание 2. Ханойская башня =====\n";
    int disks;
    std::cout << "Введите количество дисков (1..10): ";
    std::cin >> disks;
    std::cout << "Последовательность перестановок:\n";
    int totalMoves = hanoi(disks, 1, 3, 2);
    std::cout << "Всего ходов: " << totalMoves << "  (2^n - 1 = "
              << (1 << disks) - 1 << ")\n";
 
    std::cout << "\n===== Задание 3. Быстрая сортировка vs сортировка выбором =====\n";
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> dist(0, 1000000);
 
    const int sizes[] = {1000, 5000, 20000};
    std::cout << std::left << std::setw(10) << " N"
              << std::setw(22) << "Быстрая (мс)"
              << std::setw(20) << "Выбором (мс)" << "\n";
 
    for (int idx = 0; idx < 3; ++idx)
    {
        int N = sizes[idx];
        int* arr = new int[N];
        int* tmp = new int[N];
        for (int i = 0; i < N; ++i) arr[i] = dist(gen);
 
        for (int i = 0; i < N; ++i) tmp[i] = arr[i];
        auto t1 = std::chrono::steady_clock::now();
        quicksort(tmp, 0, N - 1);
        auto t2 = std::chrono::steady_clock::now();
        double msQuick = std::chrono::duration<double, std::milli>(t2 - t1).count();
 
        for (int i = 0; i < N; ++i) tmp[i] = arr[i];
        t1 = std::chrono::steady_clock::now();
        selectionSort(tmp, N);
        t2 = std::chrono::steady_clock::now();
        double msSel = std::chrono::duration<double, std::milli>(t2 - t1).count();
 
        std::cout << std::setw(10) << N << std::setw(22) << std::fixed
                  << std::setprecision(3) << msQuick
                  << std::setw(20) << msSel << "\n";
 
        delete[] arr;
        delete[] tmp;
    }
 
    std::cout << "\n===== Задание 4*. Перестановки строки =====\n";
    char s[64];
    std::cout << "Введите строку (не более 6 символов): ";
    std::cin >> s;
    int count = 0;
    permute(s, 0, strLen(s) - 1, count);
    std::cout << "Всего перестановок: " << count << "\n";
 
    std::cout << "\n===== Задание 5*. Числа Фибоначчи =====\n";
    int f;
    std::cout << "Введите n (0..45) для Фибоначчи: ";
    std::cin >> f;
 
    auto t1 = std::chrono::steady_clock::now();
    long long naive = fibNaive(f);
    auto t2 = std::chrono::steady_clock::now();
    double msNaive = std::chrono::duration<double, std::milli>(t2 - t1).count();
 
    long long* memo = new long long[f + 1]();
    t1 = std::chrono::steady_clock::now();
    long long fast = fibMemo(f, memo);
    t2 = std::chrono::steady_clock::now();
    double msMemo = std::chrono::duration<double, std::milli>(t2 - t1).count();
    delete[] memo;
 
    std::cout << "F(" << f << ") наивно = " << naive << " (" << msNaive
              << " мс)\n";
    std::cout << "F(" << f << ") с мемоизацией = " << fast << " (" << msMemo
              << " мс)\n";
 
    std::cout << "\n===== Вариант 7. Рекурсивная проверка упорядоченности =====\n";
    int sortedArr[] = {1, 3, 5, 7, 9, 11};
    int unsortedArr[] = {4, 2, 9, 1, 7};
    std::cout << "Массив {1,3,5,7,9,11} упорядочен: "
              << (isSortedRec(sortedArr, 6) ? "да" : "нет") << "\n";
    std::cout << "Массив {4,2,9,1,7} упорядочен: "
              << (isSortedRec(unsortedArr, 5) ? "да" : "нет") << "\n";
 
    int key;
    std::cout << "Введите число для рекурсивного двоичного поиска: ";
    std::cin >> key;
    int found = binarySearchRec(sortedArr, 0, 5, key);
    if (found >= 0)
        std::cout << "Число " << key << " найдено на позиции " << found << "\n";
    else
        std::cout << "Число " << key << " не найдено\n";
 
    return 0;
}
