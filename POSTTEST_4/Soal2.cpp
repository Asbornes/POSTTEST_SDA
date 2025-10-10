#include <iostream>
#include <string>

using namespace std;

struct Node {
    char data;
    Node* next;
};


void push(Node*& top, char data) {
    Node* newNode = new Node{data, top};
    top = newNode;
}

char pop(Node*& top) {
    if (top == nullptr) {
        return '\0';
    }
    
    Node* temp = top;
    char poppedValue = temp->data;
    
    top = top->next;
    delete temp;
    
    return poppedValue;
}

bool isMatching(char char1, char char2) {
    if (char1 == '(' && char2 == ')') return true;
    if (char1 == '{' && char2 == '}') return true;
    if (char1 == '[' && char2 == ']') return true;
    return false;
}


bool areBracketsBalanced(string expr) {
    Node* stackTop = nullptr;

    for (char c : expr) {
        if (c == '(' || c == '{' || c == '[') {
            push(stackTop, c);
            continue;
        }

        if (c == ')' || c == '}' || c == ']') {
            if (stackTop == nullptr) {
                return false; 
            }

            char poppedChar = pop(stackTop);
            
            if (!isMatching(poppedChar, c)) {
                return false; 
            }
        }
    }

    return (stackTop == nullptr);
}

int main() {
    string expr1 = "{[()]}";
    cout << expr1 << " -> " << (areBracketsBalanced(expr1) ? "Seimbang" : "Tidak Seimbang") << endl;

    string expr2 = "{[(])}";
    cout << expr2 << " -> " << (areBracketsBalanced(expr2) ? "Seimbang" : "Tidak Seimbang") << endl;

    return 0;
}