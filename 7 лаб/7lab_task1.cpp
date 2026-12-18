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
