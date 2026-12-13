#include <iostream>
#include <string>
#include <stack>
using namespace std;

class ArrayStack {
    int* arr;
    int top;
    int capacity;

public:
    ArrayStack() {
        capacity = 2;
        arr = new int[capacity];
        top = -1;
    }

    void push(int x) {
        if (top == capacity - 1) {
            capacity *= 2;
            int* temp = new int[capacity];

            for (int i = 0; i <= top; i++)
                temp[i] = arr[i];

            delete[] arr;
            arr = temp;
        }

        arr[++top] = x;
        cout << "Value pushed\n";
    }

    void pop() {
        if (top == -1)
            cout << "Stack Underflow\n";
        else {
            cout << "Removed: " << arr[top--] << endl;
        }
    }

    void showTop() {
        if (top == -1)
            cout << "Stack is Empty\n";
        else
            cout << "Top: " << arr[top] << endl;
    }

    void display() {
        if (top == -1) {
            cout << "Stack is Empty\n";
            return;
        }

        for (int i = top; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }

    ~ArrayStack() {
        delete[] arr;
    }
};

class LinkedStack {
    struct Node {
        int data;
        Node* next;
    };

    Node* top;

public:
    LinkedStack() {
        top = NULL;
    }

    void push(int x) {
        Node* n = new Node;
        n->data = x;
        n->next = top;
        top = n;
        cout << "Value pushed\n";
    }

    void pop() {
        if (top == NULL) {
            cout << "Stack Underflow\n";
        }
        else {
            Node* temp = top;
            cout << "Removed: " << top->data << endl;
            top = top->next;
            delete temp;
        }
    }

    void showTop() {
        if (top == NULL)
            cout << "Stack is Empty\n";
        else
            cout << "Top: " << top->data << endl;
    }

    void display() {
        Node* temp = top;

        if (temp == NULL) {
            cout << "Stack is Empty\n";
            return;
        }

        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    ~LinkedStack() {
        while (top != NULL) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

bool balanced(string s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '{' || c == '[')
            st.push(c);

        else if (c == ')' || c == '}' || c == ']') {
            if (st.empty())
                return false;

            char x = st.top();
            st.pop();

            if ((c == ')' && x != '(') ||
                (c == '}' && x != '{') ||
                (c == ']' && x != '['))
                return false;
        }
    }

    return st.empty();
}

int priority(char c) {
    if (c == '+' || c == '-')
        return 1;

    if (c == '*' || c == '/')
        return 2;

    return 0;
}

string infixToPostfix(string s) {
    stack<char> st;
    string result = "";

    for (char c : s) {
        if (c >= '0' && c <= '9')
            result += c;

        else if (c == '(')
            st.push(c);

        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                st.pop();
            }

            if (!st.empty())
                st.pop();
        }

        else {
            while (!st.empty() &&
                priority(st.top()) >= priority(c)) {
                result += st.top();
                st.pop();
            }

            st.push(c);
        }
    }

    while (!st.empty()) {
        result += st.top();
        st.pop();
    }

    return result;
}

int evaluate(string s) {
    stack<int> st;

    for (char c : s) {
        if (c >= '0' && c <= '9')
            st.push(c - '0');

        else {
            int b = st.top();
            st.pop();

            int a = st.top();
            st.pop();

            if (c == '+')
                st.push(a + b);
            else if (c == '-')
                st.push(a - b);
            else if (c == '*')
                st.push(a * b);
            else if (c == '/')
                st.push(a / b);
        }
    }

    return st.top();
}

int main() {
    ArrayStack a;
    LinkedStack l;
    stack<string> history;

    int choice, x;
    string s, postfix, text = "";

    do {
        cout << "\n1. Array Stack";
        cout << "\n2. Linked Stack";
        cout << "\n3. Balanced Brackets";
        cout << "\n4. Infix to Postfix";
        cout << "\n5. Postfix Evaluation";
        cout << "\n6. Text Editor Undo";
        cout << "\n0. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            int op;

            do {
                cout << "\n1. Push";
                cout << "\n2. Pop";
                cout << "\n3. Top";
                cout << "\n4. Display";
                cout << "\n0. Back";
                cout << "\nEnter operation: ";
                cin >> op;

                if (op == 1) {
                    cout << "Enter value: ";
                    cin >> x;

                    if (choice == 1)
                        a.push(x);
                    else
                        l.push(x);
                }

                else if (op == 2) {
                    if (choice == 1)
                        a.pop();
                    else
                        l.pop();
                }

                else if (op == 3) {
                    if (choice == 1)
                        a.showTop();
                    else
                        l.showTop();
                }

                else if (op == 4) {
                    if (choice == 1)
                        a.display();
                    else
                        l.display();
                }

            } while (op != 0);
        }

        else if (choice == 3) {
            cout << "Enter brackets: ";
            cin >> s;

            if (balanced(s))
                cout << "Balanced Brackets";
            else
                cout << "Unbalanced Brackets";
        }

        else if (choice == 4) {
            cout << "Enter infix expression: ";
            cin >> s;

            postfix = infixToPostfix(s);

            cout << "Postfix: " << postfix;
        }

        else if (choice == 5) {
            cout << "Enter postfix expression: ";
            cin >> s;

            cout << "Result: " << evaluate(s);
        }

        else if (choice == 6) {
            int op;

            do {
                cout << "\n1. Add Text";
                cout << "\n2. Undo";
                cout << "\n3. Display Text";
                cout << "\n0. Back";
                cout << "\nEnter choice: ";
                cin >> op;

                if (op == 1) {
                    cin.ignore();

                    cout << "Enter text: ";
                    getline(cin, s);

                    history.push(text);
                    text += s;
                }

                else if (op == 2) {
                    if (!history.empty()) {
                        text = history.top();
                        history.pop();
                        cout << "Undo Successful\n";
                    }
                    else {
                        cout << "Nothing to Undo\n";
                    }
                }

                else if (op == 3) {
                    cout << "Text: " << text << endl;
                }

            } while (op != 0);
        }

    } while (choice != 0);

    return 0;
}