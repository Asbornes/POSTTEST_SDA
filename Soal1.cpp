#include <iostream>
#include <string>
using namespace std;

struct Node {
    char data;
    Node* next;
};

// Fungsi Push dan Pop 
void push(Node*& top, char data) {
    Node* newNode = new Node;
    newNode->data = data;
    newNode->next = top;
    top = newNode;
}

char pop(Node*& top) {
    if (top == nullptr) {
        return '\0'; // Jika stack kosong
    }
    Node* temp = top;
    char popped = temp->data;
    top = top->next;
    delete temp;
    return popped;
}

string reverseString(string s) {
    Node* stackTop = nullptr;
    string reversed = "";

    //Push setiap karakter ke stack
    for (int i = 0; i < s.length(); i++) {
        push(stackTop, s[i]);
    }

    //Pop dan tambahkan ke string hasil
    while (stackTop != nullptr) {
        reversed += pop(stackTop);
    }

    return reversed;
}

int main() {
    string text = "Struktur Data"; // coba disini
    cout << "Teks asli: " << text << endl;
    cout << "Teks terbalik: " << reverseString(text) << endl; 
    return 0;
}
