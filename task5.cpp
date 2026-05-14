#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;

    Node(int d)
    {
        data = d;
        next = NULL;
    }
};

class LinkedList
{
    Node* head;

public:

    LinkedList()
    {
        head = NULL;
    }

    void insertAtBeginning(int value)
    {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    Node* insertAtEndRecursive(Node* temp, int value)
    {
        if (temp == NULL)
            return new Node(value);

        temp->next = insertAtEndRecursive(temp->next, value);

        return temp;
    }

    void insertAtEnd(int value)
    {
        head = insertAtEndRecursive(head, value);
    }

    Node* insertAtPositionRecursive(Node* temp, int value, int pos)
    {
        if (pos == 1)
        {
            Node* newNode = new Node(value);
            newNode->next = temp;
            return newNode;
        }

        if (temp == NULL)
            return NULL;

        temp->next =
            insertAtPositionRecursive(temp->next, value, pos - 1);

        return temp;
    }

    void insertAtPosition(int value, int pos)
    {
        head = insertAtPositionRecursive(head, value, pos);
    }

    Node* deleteByValueRecursive(Node* temp, int value)
    {
        if (temp == NULL)
            return NULL;

        if (temp->data == value)
        {
            Node* del = temp->next;
            delete temp;
            return del;
        }

        temp->next =
            deleteByValueRecursive(temp->next, value);

        return temp;
    }

    void deleteByValue(int value)
    {
        head = deleteByValueRecursive(head, value);
    }

    Node* deleteAtPositionRecursive(Node* temp, int pos)
    {
        if (temp == NULL)
            return NULL;

        if (pos == 1)
        {
            Node* del = temp->next;
            delete temp;
            return del;
        }

        temp->next =
            deleteAtPositionRecursive(temp->next, pos - 1);

        return temp;
    }

    void deleteAtPosition(int pos)
    {
        head = deleteAtPositionRecursive(head, pos);
    }

    int searchRecursive(Node* temp, int value, int pos)
    {
        if (temp == NULL)
            return -1;

        if (temp->data == value)
            return pos;

        return searchRecursive(temp->next, value, pos + 1);
    }

    int search(int value)
    {
        return searchRecursive(head, value, 1);
    }

    void printRecursive(Node* temp)
    {
        if (temp == NULL)
            return;

        cout << temp->data << " ";

        printRecursive(temp->next);
    }

    void print()
    {
        printRecursive(head);
        cout << endl;
    }
};

int main()
{
    LinkedList list;

    list.insertAtBeginning(10);
    list.insertAtEnd(20);
    list.insertAtEnd(30);

    list.print();

    list.insertAtPosition(15, 2);

    list.print();

    list.deleteByValue(20);

    list.print();

    cout << list.search(30);

    return 0;
}