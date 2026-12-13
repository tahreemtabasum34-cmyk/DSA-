#include <iostream>
using namespace std;

void merge(int a[], int l, int m, int r)
{
    int temp[100];
    int i = l, j = m + 1, k = l;

    while (i <= m && j <= r)
    {
        if (a[i] < a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while (i <= m)
        temp[k++] = a[i++];

    while (j <= r)
        temp[k++] = a[j++];

    for (int x = l; x <= r; x++)
        a[x] = temp[x];
}

void mergeSort(int a[], int l, int r)
{
    if (l < r)
    {
        int m = (l + r) / 2;

        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);

        merge(a, l, m, r);
    }
}

void quickSort(int a[], int low, int high)
{
    if (low < high)
    {
        int pivot = a[high];
        int i = low - 1;

        for (int j = low; j < high; j++)
        {
            if (a[j] < pivot)
            {
                i++;

                int t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
        }

        int t = a[i + 1];
        a[i + 1] = a[high];
        a[high] = t;

        int p = i + 1;

        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int main()
{
    int a[100], b[100], c[100], n;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        b[i] = a[i];
        c[i] = a[i];
    }

    mergeSort(b, 0, n - 1);

    cout << "\nMerge Sort: ";

    for (int i = 0; i < n; i++)
        cout << b[i] << " ";

    quickSort(c, 0, n - 1);

    cout << "\nQuick Sort: ";

    for (int i = 0; i < n; i++)
        cout << c[i] << " ";

    return 0;
}