#include <iostream>
#include <queue>
using namespace std;

// Struktur Node untuk menyimpan suhu
struct Node {
    int temp;
    Node* left;
    Node* right;

    Node(int t) {
        temp = t;
        left = right = nullptr;
    }
};

// Insert data suhu
Node* insertNode(Node* root, int temp) {
    if (root == nullptr) return new Node(temp);

    if (temp < root->temp)
        root->left = insertNode(root->left, temp);
    else if (temp > root->temp)
        root->right = insertNode(root->right, temp);

    return root;
}

// Cari suhu tertentu
bool searchNode(Node* root, int temp) {
    if (root == nullptr) return false;
    if (root->temp == temp) return true;
    if (temp < root->temp) return searchNode(root->left, temp);
    return searchNode(root->right, temp);
}

// Inorder (terurut)
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->temp << " ";
    inorder(root->right);
}

// Cari suhu minimum
int findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;
    return root->temp;
}

// Cari suhu maksimum
int findMax(Node* root) {
    while (root->right != nullptr)
        root = root->right;
    return root->temp;
}

// Hapus node suhu
Node* findMinNode(Node* root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int temp) {
    if (root == nullptr) return nullptr;

    if (temp < root->temp)
        root->left = deleteNode(root->left, temp);
    else if (temp > root->temp)
        root->right = deleteNode(root->right, temp);
    else {
        // Tidak punya anak
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }
        // Satu anak
        else if (root->left == nullptr) {
            Node* tempNode = root->right;
            delete root;
            return tempNode;
        }
        else if (root->right == nullptr) {
            Node* tempNode = root->left;
            delete root;
            return tempNode;
        }

        // Dua anak → ambil successor (nilai terkecil di kanan)
        Node* successor = findMinNode(root->right);
        root->temp = successor->temp;
        root->right = deleteNode(root->right, successor->temp);
    }

    return root;
}

// Count nodes
int countNodes(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Sum nodes
int sumNodes(Node* root) {
    if (root == nullptr) return 0;
    return root->temp + sumNodes(root->left) + sumNodes(root->right);
}

// Level-order (mirip reading data sensor per level)
void levelOrder(Node* root) {
    if (root == nullptr) {
        cout << "(kosong)" << endl;
        return;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* t = q.front();
        q.pop();
        cout << t->temp << " ";

        if (t->left != nullptr) q.push(t->left);
        if (t->right != nullptr) q.push(t->right);
    }
}

int main() {
    Node* root = nullptr;
    int pilih, suhu;

    do {
        cout << "\n=== Sistem Monitoring Suhu Harian (BST) ===\n";
        cout << "1. Tambah Data Suhu\n";
        cout << "2. Cari Suhu\n";
        cout << "3. Tampilkan Suhu Terurut\n";
        cout << "4. Hapus Suhu\n";
        cout << "5. Suhu Minimum\n";
        cout << "6. Suhu Maksimum\n";
        cout << "7. Level-order\n";
        cout << "8. Jumlah Data Suhu\n";
        cout << "9. Total Nilai Suhu\n";
        cout << "10. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                cout << "Masukkan suhu: ";
                cin >> suhu;
                root = insertNode(root, suhu);
                break;

            case 2:
                cout << "Cari suhu: ";
                cin >> suhu;
                if (searchNode(root, suhu))
                    cout << "Suhu ditemukan.\n";
                else
                    cout << "Suhu tidak ditemukan.\n";
                break;

            case 3:
                cout << "Data suhu (urutan naik): ";
                inorder(root);
                cout << endl;
                break;

            case 4:
                cout << "Hapus suhu: ";
                cin >> suhu;
                root = deleteNode(root, suhu);
                break;

            case 5:
                cout << "Suhu minimum: " << findMin(root) << endl;
                break;

            case 6:
                cout << "Suhu maksimum: " << findMax(root) << endl;
                break;

            case 7:
                cout << "Level-order: ";
                levelOrder(root);
                cout << endl;
                break;

            case 8:
                cout << "Jumlah data suhu: " << countNodes(root) << endl;
                break;

            case 9:
                cout << "Total nilai suhu: " << sumNodes(root) << endl;
                break;

            case 10:
                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 10);

    return 0;
}
