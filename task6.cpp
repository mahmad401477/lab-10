#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* prev;
    Node* next;

    Node(int d)
    {
        data = d;
        prev = NULL;
        next = NULL;
    }
};

class DoublyLinkedList
{
    Node* head;

public:

    DoublyLinkedList()
    {
        head = NULL;
    }

    Node* insertEnd(Node* temp, int value)
    {
        if (temp == NULL)
            return new Node(value);

        if (temp->next == NULL)
        {
            Node* newNode = new Node(value);

            temp->next = newNode;
            newNode->prev = temp;

            return temp;
        }

        temp->next = insertEnd(temp->next, value);

        return temp;
    }

    void insertAtEnd(int value)
    {
        head = insertEnd(head, value);
    }

    void printForward(Node* temp)
    {
        if (temp == NULL)
            return;

        cout << temp->data << " ";

        printForward(temp->next);
    }

    void print()
    {
        printForward(head);
        cout << endl;
    }

    void printReverse(Node* temp)
    {
        if (temp == NULL)
            return;

        printReverse(temp->next);

        cout << temp->data << " ";
    }

    void reversePrint()
    {
        printReverse(head);
        cout << endl;
    }

    Node* getLast(Node* temp)
    {
        if (temp == NULL || temp->next == NULL)
            return temp;

        return getLast(temp->next);
    }

    bool palindrome(Node* left, Node* right)
    {
        if (left == right || right->next == left)
            return true;

        if (left->data != right->data)
            return false;

        return palindrome(left->next, right->prev);
    }

    bool isPalindrome()
    {
        Node* last = getLast(head);

        return palindrome(head, last);
    }
};

int main()
{
    DoublyLinkedList list;

    list.insertAtEnd(1);
    list.insertAtEnd(2);
    list.insertAtEnd(2);
    list.insertAtEnd(1);

    list.print();

    list.reversePrint();

    if (list.isPalindrome())
        cout << "Palindrome";
    else
        cout << "Not Palindrome";

    return 0;
}