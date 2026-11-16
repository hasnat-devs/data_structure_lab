#include <iostream>
#include <algorithm>
using namespace std;
class Node {
public:
    int data;
    int height;
    Node* left;
    Node* right;
    Node(int value) {
        data = value;
        height = 1;
        left = NULL;
        right = NULL;    }};
class AVLTree {
private:
    Node* root;
    int getHeight(Node* n) {
        if (n == NULL) {
            return 0;        }
        return n->height;    }
    int getBalance(Node* n) {
        if (n == NULL) {
            return 0;        }
        return getHeight(n->left) - getHeight(n->right);    }
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;
        x->right = y;
        y->left = temp;
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        return x;    }
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;
        y->left = x;
        x->right = temp;
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        return y;    }
    Node* insert(Node* node, int value) {
        if (node == NULL) {
            return new Node(value);        }
        if (value < node->data) {
            node->left = insert(node->left, value);
        } else if (value > node->data) {
            node->right = insert(node->right, value);
        } else {
            return node;        }
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);
        if (balance > 1 && value < node->left->data) {
            return rightRotate(node);        }
        if (balance < -1 && value > node->right->data) {
            return leftRotate(node);        }
        if (balance > 1 && value > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);        }
        if (balance < -1 && value < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);        }
        return node;    }
    void inorder(Node* node) {
        if (node == NULL) {
            return;        }
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);    }
    void displayNodeDetails(Node* node) {
        if (node == NULL) {
            return;        }
        displayNodeDetails(node->left);
        cout << "Token: " << node->data
             << " | Height: " << node->height
             << " | Balance Factor: " << getBalance(node) << endl;
        displayNodeDetails(node->right);    }
    void displayStructure(Node* node, int space = 0) {
        if (node == NULL) {
            return;        }        
		space += 5;
        displayStructure(node->right, space);
        cout << endl;
        for (int i = 5; i < space; i++) {
            cout << " ";        }
        cout << node->data << endl;
        displayStructure(node->left, space);    }
    void destroy(Node* node) {
        if (node == NULL) {
            return;        }
        destroy(node->left);
        destroy(node->right);
        delete node;    }
public:
    AVLTree() {
        root = NULL;    }
    ~AVLTree() {
        destroy(root);    }
    void insertToken(int value) {
        root = insert(root, value);    }
    void showResults() {
        cout << "In-order Traversal (Sorted Appointment Tokens):" << endl;
        inorder(root);
        cout << endl << endl;
        cout << "Node Heights and Balance Factors:" << endl;
        displayNodeDetails(root);
        cout << endl;
        cout << "Final Balanced AVL Tree Structure:" << endl;
        displayStructure(root);    }};
int main() {
    AVLTree hospitalQueue;
    int tokens[] = {15, 25, 35, 45, 55, 65, 75};
    int n = 7;
    for (int i = 0; i < n; i++) {
        hospitalQueue.insertToken(tokens[i]);    }
    cout << "=== Hospital Appointment System (AVL Tree) ===" << endl << endl;
    hospitalQueue.showResults();
    return 0;}
