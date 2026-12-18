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