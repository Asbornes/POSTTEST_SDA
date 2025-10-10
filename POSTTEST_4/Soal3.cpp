#include <iostream>
#include <string>
using namespace std;

struct Node {
    string document;
    Node* next;
};

// Fungsi ENQUEUE – menambahkan dokumen ke akhir antrian
void enqueue(Node*& front, Node*& rear, string document) {
    Node* newNode = new Node{document, nullptr};

    // Jika queue kosong
    if (front == nullptr) {
        front = newNode;
        rear = newNode;
    } 
    // Jika tidak kosong
    else {
        rear->next = newNode; // sambungkan node baru di belakang
        rear = newNode;       // perbarui posisi rear
    }
}

// Fungsi DEQUEUE – menghapus dokumen dari depan antrian
string dequeue(Node*& front, Node*& rear) {
    if (front == nullptr) return ""; // queue kosong

    // Simpan dokumen di node terdepan
    string doc = front->document;

    // Geser front ke node berikutnya
    Node* temp = front;
    front = front->next;

    // Jika setelah dihapus antrian kosong, rear juga diset nullptr
    if (front == nullptr) {
        rear = nullptr;
    }

    // Hapus node lama dari memori
    delete temp;

    // Kembalikan nama dokumen yang dikeluarkan
    return doc;
}

// Fungsi memproses seluruh dokumen dalam antrian
void processAllDocuments(Node*& front, Node*& rear) {
    while (front != nullptr) {
        string doc = dequeue(front, rear);
        cout << "Memproses: " << doc << endl;
    }
}

int main() {
    Node* front = nullptr;
    Node* rear = nullptr;

    enqueue(front, rear, "Document1.pdf");
    enqueue(front, rear, "Report.docx");
    enqueue(front, rear, "Presentation.pptx");

    cout << "Memulai pemrosesan antrian printer:" << endl;
    processAllDocuments(front, rear);

    return 0;
}
