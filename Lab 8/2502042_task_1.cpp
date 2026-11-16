#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string name;
    string role;
    Node* left;
    Node* right;

    Node(string memberName, string memberRole) {
        name = memberName;
        role = memberRole;
        left = NULL;
        right = NULL;
    }
};

class BinaryTree {
private:
    Node* root;

    void displayHierarchy(Node* node) {
        if (node == NULL) {
            return;
        }

        cout << "Member: " << node->name << " [" << node->role << "]" << endl;

        if (node->left != NULL) {
            cout << "  Left Child:  " << node->left->name << " [" << node->left->role << "]" << endl;
        } else {
            cout << "  Left Child:  None" << endl;
        }

        if (node->right != NULL) {
            cout << "  Right Child: " << node->right->name << " [" << node->right->role << "]" << endl;
        } else {
            cout << "  Right Child: None" << endl;
        }

        cout << endl;

        displayHierarchy(node->left);
        displayHierarchy(node->right);
    }

    void destroy(Node* node) {
        if (node == NULL) {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinaryTree() {
        root = NULL;
    }

    ~BinaryTree() {
        destroy(root);
    }

    void createHierarchy() {
        root = new Node("Mr. Sharif Hussain", "HOD");

        root->left = new Node("Dr. Ayesha Khan", "Academic Coordinator");
        root->right = new Node("Prof. Bilal Ahmed", "Research Coordinator");

        root->left->left = new Node("Dr. Usman Tariq", "Assistant Professor");
        root->left->right = new Node("Ms. Sara Malik", "Lecturer");
        root->right->left = new Node("Dr. Hamza Ali", "Senior Lecturer");
        root->right->right = new Node("Mr. Zain Raza", "Lab Engineer");
    }

    void display() {
        if (root == NULL) {
            cout << "Tree is empty." << endl;
            return;
        }
        displayHierarchy(root);
    }
};

int main() {
    BinaryTree department;
    department.createHierarchy();

    cout << "--- University Department Hierarchy ---" << endl << endl;
    department.display();

    return 0;
}
