#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id; string name; double salary; Node* next;
    Node(int i, string n, double s) : id(i), name(n), salary(s), next(NULL) {}
};

class HashTable {
    Node* table[10];
public:
    HashTable() { for (int i = 0; i < 10; i++) table[i] = NULL; }
    int hashFunc(int id) { return id % 10; }
    void insert(int id, string name, double salary) {
        int idx = hashFunc(id);
        Node* n = new Node(id, name, salary);
        n->next = table[idx]; table[idx] = n;
    }
    void search(int id) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { cout << "Found: " << t->id << " " << t->name << " $" << t->salary << endl; return; }
            t = t->next;
        }
        cout << "Not Found\n";    }
    void update(int id, string name, double salary) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { t->name = name; t->salary = salary; cout << "Updated " << id << endl; return; }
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
            cout << i << ": "; Node* t = table[i];
            while (t) { cout << "[" << t->id << "," << t->name << ",$" << t->salary << "] -> "; t = t->next; }
            cout << "NULL\n";
        }
        cout << "-------------------\n";    }};
int main() {
    HashTable ht;
    int ids[] = {301, 311, 321, 302, 312, 322};
    for (int i = 0; i < 6; i++) ht.insert(ids[i], "Employee", 50000);
    ht.display();
    ht.search(311);
    ht.update(311, "Sara", 75000); ht.display();
    ht.remove(302); ht.display();
}
