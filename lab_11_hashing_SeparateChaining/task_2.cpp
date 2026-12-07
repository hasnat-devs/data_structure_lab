#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id; string title, author; Node* next;
    Node(int i, string t, string a) : id(i), title(t), author(a), next(NULL) {}
};
class HashTable {
    Node* table[10];
public:
    HashTable() { for (int i = 0; i < 10; i++) table[i] = NULL; }
    int hashFunc(int id) { return id % 10; }
    void insert(int id, string title, string author) {
        int idx = hashFunc(id);
        Node* n = new Node(id, title, author);
        n->next = table[idx]; table[idx] = n;    }
    void search(int id) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { cout << "Found: " << t->id << " " << t->title << " by " << t->author << endl; return; }
            t = t->next;
        }
        cout << "Not Found\n";    }
    void update(int id, string title, string author) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { t->title = title; t->author = author; cout << "Updated " << id << endl; return; }
            t = t->next;
        }
    }
    void remove(int id) {
        int idx = hashFunc(id); Node *t = table[idx], *prev = NULL;
        while (t && t->id != id) { prev = t; t = t->next; }
        if (!t) return;
        if (!prev) table[idx] = t->next; else prev->next = t->next;
        delete t; cout << "Deleted " << id << endl;
    }
    void display() {
        for (int i = 0; i < 10; i++) {
            cout << i << ": "; Node* t = table[i];
            while (t) { cout << "[" << t->id << "," << t->title << "," << t->author << "] -> "; t = t->next; }
            cout << "NULL\n";
        }
        cout << "-------------------\n";
    }};
int main() {
    HashTable ht;
    int ids[] = {201, 211, 221, 202, 212, 222, 203};
    for (int i = 0; i < 7; i++) ht.insert(ids[i], "Book", "Author");
    ht.display();
    ht.search(211);
    ht.update(211, "DSA", "Cormen"); ht.display();
    ht.remove(222); ht.display();
}
