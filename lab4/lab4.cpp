#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
    Node* prev;
};

Node* head = NULL;

void insert()
{
    Node* n = new Node;
    cout << "Enter value: ";
    cin >> n->data;
    n->next = NULL;
    n->prev = NULL;

    if (head == NULL)
        head = n;
    else
    {
        Node* t = head;
        while (t->next != NULL)
            t = t->next;
        t->next = n;
    }
}

void display()
{
    Node* t = head;

    if (t == NULL)
    {
        cout << "List is empty\n";
        return;
    }

    while (t != NULL)
    {
        cout << t->data << " -> ";
        t = t->next;
    }

    cout << "NULL\n";
}

void search()
{
    int x;
    cout << "Enter value to search: ";
    cin >> x;

    Node* t = head;

    while (t != NULL)
    {
        if (t->data == x)
        {
            cout << "Value Found\n";
            return;
        }
        t = t->next;
    }

    cout << "Value Not Found\n";
}

void deleteNode()
{
    int x;
    cout << "Enter value to delete: ";
    cin >> x;

    Node* t = head;
    Node* p = NULL;

    while (t != NULL && t->data != x)
    {
        p = t;
        t = t->next;
    }

    if (t == NULL)
    {
        cout << "Value Not Found\n";
        return;
    }

    if (p == NULL)
        head = t->next;
    else
        p->next = t->next;

    delete t;
    cout << "Deleted Successfully\n";
}

void reverse()
{
    Node* p = NULL;
    Node* c = head;
    Node* n = NULL;

    while (c != NULL)
    {
        n = c->next;
        c->next = p;
        p = c;
        c = n;
    }

    head = p;
    cout << "List Reversed\n";
}

void doubly()
{
    Node* h = NULL;
    Node* t = NULL;
    int n, x;

    cout << "How many nodes? ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter value: ";
        cin >> x;

        Node* p = new Node;
        p->data = x;
        p->next = NULL;
        p->prev = t;

        if (h == NULL)
            h = p;
        else
            t->next = p;

        t = p;
    }

    cout << "Forward: ";
    Node* p = h;

    while (p != NULL)
    {
        cout << p->data << " <-> ";
        p = p->next;
    }

    cout << "NULL\n";

    cout << "Backward: ";
    while (t != NULL)
    {
        cout << t->data << " <-> ";
        t = t->prev;
    }

    cout << "NULL\n";
}

void circular()
{
    Node* h = NULL;
    Node* t = NULL;
    int n, x;

    cout << "How many nodes? ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter value: ";
        cin >> x;

        Node* p = new Node;
        p->data = x;

        if (h == NULL)
        {
            h = p;
            t = p;
            p->next = h;
        }
        else
        {
            t->next = p;
            t = p;
            t->next = h;
        }
    }

    cout << "Circular List: ";

    if (h != NULL)
    {
        Node* p = h;
        do
        {
            cout << p->data << " -> ";
            p = p->next;
        } while (p != h);

        cout << "Back to Head\n";
    }
}

void cycle()
{
    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            cout << "Cycle Found\n";
            return;
        }
    }

    cout << "No Cycle Found\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== LAB 4 =====\n";
        cout << "1. Insert Singly List\n";
        cout << "2. Display Singly List\n";
        cout << "3. Search\n";
        cout << "4. Delete\n";
        cout << "5. Reverse\n";
        cout << "6. Doubly Linked List\n";
        cout << "7. Circular Linked List\n";
        cout << "8. Detect Cycle\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
            insert();
        else if (choice == 2)
            display();
        else if (choice == 3)
            search();
        else if (choice == 4)
            deleteNode();
        else if (choice == 5)
            reverse();
        else if (choice == 6)
            doubly();
        else if (choice == 7)
            circular();
        else if (choice == 8)
            cycle();
        else if (choice == 0)
            cout << "Program Ended\n";
        else
            cout << "Invalid Choice\n";

    } while (choice != 0);

    return 0;
}