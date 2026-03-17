#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* prev;
    Node* next;
};

struct DoublyList
{
    Node* head;
    Node* tail;
};

void InitList(DoublyList& list)
{
    list.head = nullptr;
    list.tail = nullptr;
}

Node* CreateNode(int value)
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

void Append(DoublyList& list, int value)
{
    Node* newNode = CreateNode(value);

    if (list.head == nullptr)
    {
        list.head = newNode;
        list.tail = newNode;
    }
    else
    {
        newNode->prev = list.tail;
        list.tail->next = newNode;
        list.tail = newNode;
    }
}

void ReadListRec(DoublyList& list, int n, int index = 1)
{
    if (index > n)
        return;

    int value;
    cout << "Enter element #" << index << ": ";
    cin >> value;
    Append(list, value);

    ReadListRec(list, n, index + 1);
}

void PrintListRec(Node* current)
{
    if (current == nullptr)
    {
        cout << endl;
        return;
    }

    cout << current->data << " ";
    PrintListRec(current->next);
}

bool IsPartOfListRec(Node* p1, Node* p2)
{
    if (p1 == nullptr)
        return true;

    if (p2 == nullptr)
        return false;

    if (p1->data == p2->data)
        return IsPartOfListRec(p1->next, p2->next);

    return IsPartOfListRec(p1, p2->next);
}

bool IsPartOfList(const DoublyList& L1, const DoublyList& L2)
{
    return IsPartOfListRec(L1.head, L2.head);
}

void ClearListRec(Node* current)
{
    if (current == nullptr)
        return;

    ClearListRec(current->next);
    delete current;
}

void ClearList(DoublyList& list)
{
    ClearListRec(list.head);
    list.head = nullptr;
    list.tail = nullptr;
}

int main()
{
    DoublyList L1, L2;
    InitList(L1);
    InitList(L2);

    int n1, n2;

    cout << "Enter number of elements in list L1: ";
    cin >> n1;
    ReadListRec(L1, n1);

    cout << "\nEnter number of elements in list L2: ";
    cin >> n2;
    ReadListRec(L2, n2);

    cout << "\nList L1: ";
    PrintListRec(L1.head);

    cout << "List L2: ";

    PrintListRec(L2.head);

    if (IsPartOfList(L1, L2))
        cout << "\nList L1 is contained in list L2 in the same order." << endl;
    else
        cout << "\nList L1 is NOT contained in list L2 in the same order." << endl;

    ClearList(L1);
    ClearList(L2);

    return 0;
}