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