
#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
    int a[100], n, choice, key;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    do
    {
        cout << "\n1. Linear Search";
        cout << "\n2. Binary Search";
        cout << "\n3. Insertion Sort";
        cout << "\n4. Selection Sort";
        cout << "\n5. Built-in Sort";
        cout << "\n6. Display";
        cout << "\n0. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Enter value: ";
            cin >> key;

            int found = -1;

            for (int i = 0; i < n; i++)
            {
                if (a[i] == key)
                {
                    found = i;
                    break;
                }
            }

            cout << "Position: " << found;
        }

        else if (choice == 2)
        {
            sort(a, a + n);

            cout << "Enter value: ";
            cin >> key;

            int low = 0, high = n - 1, mid;
            int found = -1;

            while (low <= high)
            {
                mid = (low + high) / 2;

                if (a[mid] == key)
                {
                    found = mid;
                    break;
                }
                else if (a[mid] < key)
                    low = mid + 1;
                else
                    high = mid - 1;
            }

            cout << "Position: " << found;
        }

        else if (choice == 3)
        {
            for (int i = 1; i < n; i++)
            {
                int key = a[i];
                int j = i - 1;

                while (j >= 0 && a[j] > key)
                {
                    a[j + 1] = a[j];
                    j--;
                }

                a[j + 1] = key;
            }

            cout << "Insertion Sort Done";
        }

        else if (choice == 4)
        {
            for (int i = 0; i < n - 1; i++)
            {
                int min = i;

                for (int j = i + 1; j < n; j++)
                {
                    if (a[j] < a[min])
                        min = j;
                }

                swap(a[i], a[min]);
            }

            cout << "Selection Sort Done";
        }

        else if (choice == 5)
        {
            sort(a, a + n);
            cout << "Built-in Sort Done";
        }

        else if (choice == 6)
        {
            for (int i = 0; i < n; i++)
                cout << a[i] << " ";
        }

    } while (choice != 0);

    return 0;
}