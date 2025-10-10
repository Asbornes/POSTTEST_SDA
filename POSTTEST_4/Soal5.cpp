#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

void exchangeHeadAndTail(Node *&head_ref) {
    // Hanya berjalan jika ada 2 node atau lebih
    if (head_ref == nullptr || head_ref->next == head_ref) {
        return; // tidak ada yang perlu ditukar
    }

    Node* head = head_ref;
    Node* tail = head_ref->prev;  // tail = prev dari head

    // Jika hanya 2 node, cukup tukar head dan tail
    if (head->next == tail) {
        head->next = head;
        head->prev = tail;
        tail->next = tail;
        tail->prev = head;
        head_ref = tail; // update head baru
        return;
    }

    // Simpan tetangga head dan tail
    Node* headNext = head->next;
    Node* tailPrev = tail->prev;

    // Lepas head dan tail dari tempatnya
    tailPrev->next = head;
    headNext->prev = tail;

    // Sambungkan head dan tail di tempat baru
    tail->next = headNext;
    tail->prev = head->prev;   // prev head adalah tail
    head->next = head->next->next; // tidak perlu sebenarnya, tapi untuk keamanan pointer
    head->prev = tailPrev;

    // Koneksi circular tetap dijaga
    tail->prev->next = tail;
    head->next = tail->next;

    // Update koneksi utama antar head dan tail
    tailPrev->next = head;
    headNext->prev = tail;

    // Swap pointer head dan tail
    tail->next = headNext;
    headNext->prev = tail;
    tailPrev->next = head;
    head->prev = tailPrev;

    // Update head_ref
    head_ref = tail;
}

void printList(Node *head_ref)
{
    if (head_ref == nullptr)
    {
        cout << "List kosong" << endl;
        return;
    }

    Node *current = head_ref;
    do
    {
        cout << current->data << " ";
        current = current->next;
    } while (current != head_ref);
    cout << endl;
}

void insertEnd(Node *&head_ref, int data)
{
    Node *newNode = new Node{data, nullptr, nullptr};

    if (head_ref == nullptr)
    {
        newNode->next = newNode;
        newNode->prev = newNode;
        head_ref = newNode;
        return;
    }

    Node *tail = head_ref->prev;
    newNode->next = head_ref;
    newNode->prev = tail;
    head_ref->prev = newNode;
    tail->next = newNode;
}

int main()
{
    Node *head = nullptr;

    // Buat list: 1 <-> 2 <-> 3 <-> 4 <-> 5
    insertEnd(head, 1);
    insertEnd(head, 2);
    insertEnd(head, 3);
    insertEnd(head, 4);
    insertEnd(head, 5);

    cout << "List sebelum exchange: ";
    printList(head);

    exchangeHeadAndTail(head);

    cout << "List setelah exchange head dan tail: ";
    // Expected output: 5 2 3 4 1
    printList(head);

    return 0;
}
