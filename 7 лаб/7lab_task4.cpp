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
