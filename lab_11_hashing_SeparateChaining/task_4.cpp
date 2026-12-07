#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id, age; string name, doctor; Node* next;
    Node(int i, string n, int a, string d) : id(i), name(n), age(a), doctor(d), next(NULL) {}
};
class HashTable {
    Node* table[10];
public:
    HashTable() { for (int i = 0; i < 10; i++) table[i] = NULL; }
    int hashFunc(int id) { return id % 10; }
    void insert(int id, string name, int age, string doctor) {
        int idx = hashFunc(id);
        Node* n = new Node(id, name, age, doctor);
        n->next = table[idx]; table[idx] = n;}
    void search(int id) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { cout << "Found: " << t->id << " " << t->name << " (" << t->age << ") Dr." << t->doctor << endl; return; }
            t = t->next;        }
        cout << "Not Found\n";    }
    void update(int id, string name, int age, string doctor) {
        Node* t = table[hashFunc(id)];
        while (t) {
            if (t->id == id) { t->name = name; t->age = age; t->doctor = doctor; cout << "Updated " << id << endl; return; }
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
            while (t) { cout << "[" << t->id << "," << t->name << "," << t->age << ",Dr." << t->doctor << "] -> "; t = t->next; }
            cout << "NULL\n";
        }
        cout << "-------------------\n";
    }
};

int main() {
    HashTable ht;
    int ids[] = {401, 411, 421, 402, 412, 422, 403};
    for (int i = 0; i < 7; i++) ht.insert(ids[i], "Patient", 30, "Ahmed");
    ht.display();
    ht.search(411);
    ht.update(411, "Usman", 45, "Zain"); ht.display();
    ht.remove(422); ht.display();
}
