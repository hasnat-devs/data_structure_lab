#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id; string name, dept; Node* next;
    Node(int i, string n, string d) : id(i), name(n), dept(d), next(NULL) {}
};
class HashTable {
    Node* table[10];
public:
    HashTable() { for (int i = 0; i < 10; i++) table[i] = NULL; }
    int hashFunc(int id) { return id % 10; }
    void insert(int id, string name, string dept) {
        int idx = hashFunc(id);
        Node* n = new Node(id, name, dept);
        n->next = table[idx]; table[idx] = n;
    }
    void search(int id) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { cout << "Found: " << t->id << " " << t->name << " " << t->dept << endl; return; }
            t = t->next;
        }
        cout << "Not Found\n";    }
    void update(int id, string name, string dept) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { t->name = name; t->dept = dept; cout << "Updated " << id << endl; return; }
            t = t->next;
        }    }
    void remove(int id) {
        int idx = hashFunc(id); Node *t = table[idx], *prev = NULL;
        while (t && t->id != id) { prev = t; t = t->next; }
        if (!t) return;
        if (!prev) table[idx] = t->next; else prev->next = t->next;
        delete t; cout << "Deleted " << id << endl;
    }
    void display() {
        for (int i = 0; i < 10; i++) {
            int count = 0; Node* t = table[i];
            cout << i << ": ";
            while (t) { cout << "[" << t->id << "," << t->name << "," << t->dept << "] -> "; count++; t = t->next; }
            cout << "NULL (Count: " << count << ")\n";
        }    }};
int main() {
    HashTable ht;
    int ids[] = {105, 115, 125, 135, 106, 116, 126};
    for (int i = 0; i < 7; i++) ht.insert(ids[i], "Student", "BSAI");
    ht.display();
    ht.search(115);
    ht.update(115, "Ali", "BSCS");
    ht.remove(125);
    ht.display();
}
