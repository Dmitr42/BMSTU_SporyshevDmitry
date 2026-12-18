#include <iostream>
#include <clocale>
 
int myStrLen(const char s[])
{
    int len = 0;
    while (s[len] != '\0')
        ++len;
    return len;
}
 
void myReverse(char s[])
{
    int len = myStrLen(s);
    for (int i = 0; i < len / 2; ++i)
    {
        char t = s[i];
        s[i] = s[len - 1 - i];
        s[len - 1 - i] = t;
    }
}
 
int countWords(const char s[])
{
    int words = 0;
    bool inWord = false;
    for (int i = 0; s[i] != '\0'; ++i)
    {
        if (s[i] == ' ' || s[i] == '\t' || s[i] == '\n')
            inWord = false;
        else if (!inWord)
        {
            inWord = true;
            ++words;
        }
    }
    return words;
}
 
int myStrStr(const char s[], const char t[])
{
    int n = myStrLen(s);
    int m = myStrLen(t);
    if (m == 0) return 0;
    for (int i = 0; i <= n - m; ++i)
    {
        int j = 0;
        while (j < m && s[i + j] == t[j])
            ++j;
        if (j == m)
            return i;
    }
    return -1;
}
 
void replaceAll(const char s[], const char t[], const char r[],
                char out[], int outSize)
{
    int n = myStrLen(s);
    int m = myStrLen(t);
    int rlen = myStrLen(r);
    int k = 0;
    int i = 0;
 
    while (i < n && k < outSize - 1)
    {
        if (m > 0 && myStrStr(s + i, t) == 0)
        {
            for (int j = 0; j < rlen && k < outSize - 1; ++j)
                out[k++] = r[j];
            i += m;
        }
        else
            out[k++] = s[i++];
    }
    out[k] = '\0';
}
 
void mergeSorted(const int a[], int n, const int b[], int m, int c[])
{
    int i = 0, j = 0, k = 0;
    while (i < n && j < m)
    {
        if (a[i] <= b[j])
            c[k++] = a[i++];
        else
            c[k++] = b[j++];
    }
    while (i < n) c[k++] = a[i++];
    while (j < m) c[k++] = b[j++];
}
 
bool myConcat(char dest[], int destSize, const char src[])
{
    int d = myStrLen(dest);
    int s = myStrLen(src);
    if (d + s + 1 > destSize)
        return false;
    for (int i = 0; i <= s; ++i)
        dest[d + i] = src[i];
    return true;
}
 
int main()
{
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
    std::cout << "Лабораторная работа N7. Вариант 7.\n\n";
 
    std::cout << "===== Задание 1. Длина, реверс, слова =====\n";
    char s1[256];
    std::cout << "Введите строку: ";
    std::cin.getline(s1, 256);
 
    std::cout << "Длина строки: " << myStrLen(s1) << "\n";
 
    myReverse(s1);
    std::cout << "Перевёрнутая строка: " << s1 << "\n";
 
    std::cout << "Количество слов в строке: " << countWords(s1) << "\n";
 
    std::cout << "\n===== Задание 2. Поиск и замена подстроки =====\n";
    char text[256], sub[128], rep[128], out[512];
    std::cout << "Введите исходную строку: ";
    std::cin.getline(text, 256);
    std::cout << "Введите подстроку для поиска: ";
    std::cin.getline(sub, 128);
    std::cout << "Введите строку-замену: ";
    std::cin.getline(rep, 128);
 
    int pos = myStrStr(text, sub);
    if (pos >= 0)
        std::cout << "Подстрока найдена с позиции " << pos << "\n";
    else
        std::cout << "Подстрока не найдена\n";
 
    replaceAll(text, sub, rep, out, 512);
    std::cout << "Результат замены: " << out << "\n";
 
    std::cout << "\n===== Задание 3. Конкатенация =====\n";
    char dest[32] = "Привет, ";
    bool ok = myConcat(dest, 32, "мир!");
    std::cout << "Конкатенация: " << dest << (ok ? "" : " (переполнение!)") << "\n";
 
    char small[8] = "abc";
    ok = myConcat(small, 8, "defghij");
    std::cout << "Попытка переполнения буфера: ";
    if (ok)
        std::cout << small << "\n";
    else
        std::cout << "ошибка — буфер слишком мал (данные не изменены: "
                  << small << ")\n";
 
    std::cout << "\n===== Вариант 7. Слияние двух отсортированных массивов =====\n";
    const int N1 = 5, N2 = 6;
    int arr1[N1], arr2[N2];
    std::cout << "Введите " << N1 << " элементов первого массива (по неубыванию): ";
    for (int i = 0; i < N1; ++i) std::cin >> arr1[i];
    std::cout << "Введите " << N2 << " элементов второго массива (по неубыванию): ";
    for (int i = 0; i < N2; ++i) std::cin >> arr2[i];
 
    int merged[N1 + N2];
    mergeSorted(arr1, N1, arr2, N2, merged);
    std::cout << "Результат слияния: ";
    for (int i = 0; i < N1 + N2; ++i)
        std::cout << merged[i] << ' ';
    std::cout << "\n";
 
    return 0;
}
