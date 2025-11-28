#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ================== CONTACT ==================

struct Contact {
    string name;
    string phone;
};

// ================== BST THEO TEN ==================

struct Node {
    Contact data;
    Node* left;
    Node* right;
};

Node* newNode(const Contact& c) {
    Node* p = new Node;
    p->data = c;
    p->left = p->right = nullptr;
    return p;
}

Node* insertBST(Node* root, const Contact& c) {
    if (!root) return newNode(c);
    if (c.name < root->data.name)
        root->left = insertBST(root->left, c);
    else
        root->right = insertBST(root->right, c);
    return root;
}

Node* searchName(Node* root, const string& name) {
    if (!root) return nullptr;
    if (root->data.name == name) return root;
    if (name < root->data.name)
        return searchName(root->left, name);
    else
        return searchName(root->right, name);
}

// in 1 dong contact theo dang bang
void printContactRow(const Contact& c) {
    cout << left << setw(25) << c.name
         << left << setw(15) << c.phone << "\n";
}

// in toan bo cay theo thu tu tang dan ten
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    printContactRow(root->data);
    inorder(root->right);
}

// ================== HASH TABLE THEO SO DIEN THOAI ==================

const int SIZE = 101;

struct HashNode {
    Contact* data; 
    HashNode* next;
};

HashNode* hashTable[SIZE];

int hashPhone(const string& s) {
    int h = 0;
    for (char c : s) {
        if (isdigit(static_cast<unsigned char>(c)))
            h = (h * 10 + (c - '0')) % SIZE;
    }
    return h;
}

void insertHash(Contact* c) {
    int idx = hashPhone(c->phone);
    HashNode* p = new HashNode;
    p->data = c;
    p->next = hashTable[idx];
    hashTable[idx] = p;
}

Contact* searchPhone(const string& phone) {
    int idx = hashPhone(phone);
    HashNode* p = hashTable[idx];
    while (p) {
        if (p->data->phone == phone) return p->data;
        p = p->next;
    }
    return nullptr;
}

// ================== MAIN ==================

void printMenu() {
    cout << "\n===== QUAN LY DANH BA DIEN THOAI =====\n";
    cout << "1. Them lien he\n";
    cout << "2. Tim theo ten (BST)\n";
    cout << "3. Tim theo so dien thoai (Bang bam)\n";
    cout << "4. In danh ba theo ten\n";
    cout << "0. Thoat\n";
    cout << "Chon: ";
}

void printTableHeader() {
    cout << "\n----- DANH BA -----\n";
    cout << left << setw(25) << "Name"
         << left << setw(15) << "Phone" << "\n";
    cout << string(40, '-') << "\n";
}

int main() {
    Node* root = nullptr;
    for (int i = 0; i < SIZE; i++) hashTable[i] = nullptr;

    int choice;

    while (true) {
        printMenu();
        if (!(cin >> choice)) {
            // neu nhap linh tinh thi thoat
            break;
        }

        if (choice == 0) {
            cout << "Tam biet!\n";
            break;
        }

        if (choice == 1) {
            Contact c;
            cin.ignore();
            cout << "Nhap ten: ";
            getline(cin, c.name);
            cout << "Nhap so dien thoai: ";
            getline(cin, c.phone);

            root = insertBST(root, c);

            // tim lai node vua chen de lay dia chi Contact trong cay
            Node* p = searchName(root, c.name);
            if (p) {
                insertHash(&p->data);
            }

            cout << "Da them!\n";
        }
        else if (choice == 2) {
            cin.ignore();
            string name;
            cout << "Nhap ten can tim: ";
            getline(cin, name);

            Node* p = searchName(root, name);
            if (p) {
                cout << "Tim thay:\n";
                printTableHeader();
                printContactRow(p->data);
            } else {
                cout << "Khong tim thay.\n";
            }
        }
        else if (choice == 3) {
            cin.ignore();
            string phone;
            cout << "Nhap so dien thoai can tim: ";
            getline(cin, phone);

            Contact* res = searchPhone(phone);
            if (res) {
                cout << "Tim thay:\n";
                printTableHeader();
                printContactRow(*res);
            } else {
                cout << "Khong tim thay.\n";
            }
        }
        else if (choice == 4) {
            if (!root) {
                cout << "Danh ba rong!\n";
            } else {
                printTableHeader();
                inorder(root);
            }
        }
        else {
            cout << "Chon sai! Nhap lai.\n";
        }
    }

    return 0;
    }
