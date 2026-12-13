#include <iostream>
using namespace std;

const int SIZE = 11;

struct Node
{
    int data;
    Node* next;
};

Node* table[SIZE] = { NULL };
int linearTable[SIZE];

int hashFunction(int key)
{
    return key % SIZE;
}

void chaining(int key)
{
    int index = hashFunction(key);

    Node* n = new Node;
    n->data = key;
    n->next = table[index];
    table[index] = n;
}

void displayChaining()
{
    cout << "\nChaining Table:\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << i << ": ";
        Node* t = table[i];

        while (t != NULL)
        {
            cout << t->data << " -> ";
            t = t->next;
        }

        cout << "NULL\n";
    }
}

void linearProbing(int key)
{
    int index = hashFunction(key);
    int i = 0;

    while (i < SIZE)
    {
        int position = (index + i) % SIZE;

        if (linearTable[position] == -1)
        {
            linearTable[position] = key;
            cout << "Inserted at index " << position << endl;
            return;
        }

        i++;
    }

    cout << "Hash Table is Full\n";
}

void displayLinear()
{
    cout << "\nLinear Probing Table:\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << i << ": ";

        if (linearTable[i] == -1)
            cout << "Empty";
        else
            cout << linearTable[i];

        cout << endl;
    }
}

void wordFrequency()
{
    char words[50][30];
    int count[50] = { 0 };
    int n = 0;

    int total;
    cout << "How many words? ";
    cin >> total;

    for (int i = 0; i < total; i++)
    {
        char w[30];
        cout << "Enter word: ";
        cin >> w;

        int found = -1;

        for (int j = 0; j < n; j++)
        {
            int k = 0;

            while (words[j][k] == w[k] && w[k] != '\0')
                k++;

            if (words[j][k] == '\0' && w[k] == '\0')
            {
                found = j;
                break;
            }
        }

        if (found == -1)
        {
            int k = 0;

            while (w[k] != '\0')
            {
                words[n][k] = w[k];
                k++;
            }

            words[n][k] = '\0';
            count[n] = 1;
            n++;
        }
        else
        {
            count[found]++;
        }
    }

    cout << "\nWord Frequencies:\n";

    for (int i = 0; i < n; i++)
        cout << words[i] << " = " << count[i] << endl;
}

int main()
{
    int choice, n, key;

    for (int i = 0; i < SIZE; i++)
        linearTable[i] = -1;

    do
    {
        cout << "\n===== LAB 6 HASHING =====\n";
        cout << "1. Insert using Chaining\n";
        cout << "2. Display Chaining\n";
        cout << "3. Insert using Linear Probing\n";
        cout << "4. Display Linear Probing\n";
        cout << "5. Word Frequency\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Enter number of keys: ";
            cin >> n;

            for (int i = 0; i < n; i++)
            {
                cout << "Enter key: ";
                cin >> key;
                chaining(key);
            }
        }
        else if (choice == 2)
            displayChaining();

        else if (choice == 3)
        {
            cout << "Enter number of keys: ";
            cin >> n;

            for (int i = 0; i < n; i++)
            {
                cout << "Enter key: ";
                cin >> key;
                linearProbing(key);
            }
        }
        else if (choice == 4)
            displayLinear();

        else if (choice == 5)
            wordFrequency();

        else if (choice == 0)
            cout << "Program Ended\n";

        else
            cout << "Invalid Choice\n";

    } while (choice != 0);

    return 0;
}