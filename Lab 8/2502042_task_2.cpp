#include <iostream>
#include <string>
#include <queue>
using namespace std;

class Node {
public:
    string category;
    Node* left;
    Node* right;

    Node(string categoryName) {
        category = categoryName;
        left = NULL;
        right = NULL;
    }
};

class BinaryTree {
private:
    Node* root;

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

    void createCategories() {
        root = new Node("All Categories");

        root->left = new Node("Electronics");
        root->right = new Node("Clothing");

        root->left->left = new Node("Mobiles");
        root->left->right = new Node("Laptops");

        root->right->left = new Node("Men");
        root->right->right = new Node("Women");

        root->right->right->left = new Node("Accessories");
    }

    void displayBFS() {
        if (root == NULL) {
            cout << "Category tree is empty." << endl;
            return;
        }

        queue<Node*> q;
        q.push(root);

        cout << "Online Shopping Categories (BFS Order):" << endl;
        while (!q.empty()) {
            Node* current = q.front();
            q.pop();

            cout << current->category;

            if (current->left != NULL) {
                q.push(current->left);
            }
            if (current->right != NULL) {
                q.push(current->right);
            }

            if (!q.empty()) {
                cout << " -> ";
            }
        }
        cout << endl;
    }
};

int main() {
    BinaryTree storeCatalog;
    storeCatalog.createCategories();
    storeCatalog.displayBFS();

    return 0;
}
