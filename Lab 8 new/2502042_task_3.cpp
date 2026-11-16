#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string folderName;
    Node* left;
    Node* right;

    Node(string name) {
        folderName = name;
        left = NULL;
        right = NULL;
    }
};
class BinaryTree {
private:
    Node* root;
    void inorder(Node* node) {
        if (node == NULL) {
            return;
        }
        inorder(node->left);
        cout << node->folderName << "  ";
        inorder(node->right);
    }
    void preorder(Node* node) {
        if (node == NULL) {
            return;
        }
        cout << node->folderName << "  ";
        preorder(node->left);
        preorder(node->right);
    }
    void postorder(Node* node) {
        if (node == NULL) {
            return;
        }
        postorder(node->left);
        postorder(node->right);
        cout << node->folderName << "  ";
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

    void createFolders() {
        root = new Node("C:");

        root->left = new Node("Users");
        root->right = new Node("Program Files");

        root->left->left = new Node("Documents");
        root->left->right = new Node("Downloads");

        root->right->left = new Node("Git");
        root->right->right = new Node("VS Code");
    }

    void showTraversals() {
        if (root == NULL) {
            cout << "Folder tree is empty." << endl;
            return;
        }

        cout << "1. In-order Traversal (Visiting Order: Left -> Root -> Right):" << endl;
        cout << "   ";
        inorder(root);
        cout << endl << endl;

        cout << "2. Pre-order Traversal (Visiting Order: Root -> Left -> Right):" << endl;
        cout << "   ";
        preorder(root);
        cout << endl << endl;

        cout << "3. Post-order Traversal (Visiting Order: Left -> Right -> Root):" << endl;
        cout << "   ";
        postorder(root);
        cout << endl;
    }
};

int main() {
    BinaryTree fileExplorer;
    fileExplorer.createFolders();

    cout << "=== Computer File Explorer (DFS Traversals) ===" << endl << endl;
    fileExplorer.showTraversals();

    return 0;
}
