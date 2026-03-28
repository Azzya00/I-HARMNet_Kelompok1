#include <iostream>
#include <string>
using namespace std;

// ================= STRUCT =================
struct paketData {
    string namaPaket;
    int harga;
};

struct User {
    string nama;
    string nomor;
    int pulsa;
};

struct Node {
    string nomor;
    User* user;
    Node* next;
};

struct TreeNode {
    string nomor;
    User* user;
    TreeNode* left;
    TreeNode* right;
};

struct StackNode {
    User* user;
    StackNode* next;
};

struct QueueNode {
    User* user;
    QueueNode* next;
};

// ================= CLASS =================
class Telekomunikasi {
private:
    Node* head;
    TreeNode* root;
    StackNode* top;
    QueueNode* front;
    QueueNode* rear;

public:
    Telekomunikasi() {
        head = nullptr;
        root = nullptr;
        top = nullptr;
        front = rear = nullptr;
    }

    // ================= LINKED LIST =================
    void insertNode(string nomor, User* user) {
        Node* newNode = new Node{nomor, user, head};
        head = newNode;
    }

    User* findUser(string nomor) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->nomor == nomor) return temp->user;
            temp = temp->next;
        }
        return nullptr;
    }

    // ================= TREE =================
    TreeNode* insertTreeNode(TreeNode* root, string nomor, User* user) {
        if (root == nullptr) {
            return new TreeNode{nomor, user, nullptr, nullptr};
        }
        if (nomor < root->nomor)
            root->left = insertTreeNode(root->left, nomor, user);
        else
            root->right = insertTreeNode(root->right, nomor, user);
        return root;
    }

    // ================= STACK =================
    void push(User* user) {
        StackNode* newNode = new StackNode{user, top};
        top = newNode;
    }

    User* pop() {
        if (top == nullptr) return nullptr;
        StackNode* temp = top;
        top = top->next;
        User* u = temp->user;
        delete temp;
        return u;
    }

    // ================= QUEUE =================
    void enqueue(User* user) {
        QueueNode* newNode = new QueueNode{user, nullptr};
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    User* dequeue() {
        if (front == nullptr) return nullptr;
        QueueNode* temp = front;
        front = front->next;
        User* u = temp->user;
        delete temp;
        return u;
    }

    // ================= REGISTER =================
    User* registerUser(string nomor) {
        string nama;
        cout << "Masukkan nama: ";
        getline(cin, nama);

        User* newUser = new User{nama, nomor, 0};
        insertNode(nomor, newUser);
        root = insertTreeNode(root, nomor, newUser);

        cout << "Registrasi berhasil!\n";
        return newUser;
    }

    // ================= LOGIN =================
    User* loginUser(string nomor) {
        User* user = findUser(nomor);
        if (user != nullptr) {
            cout << "Login berhasil\n";
            return user;
        }
        cout << "User tidak ditemukan\n";
        return nullptr;
    }

    // ================= MENU =================
    void menu(User* user) {
        int pilihan;
        do {
            cout << "\n1. Info\n2. Isi Pulsa\n3. Riwayat\n4. Keluar\n";
            cin >> pilihan;
            cin.ignore();

            switch (pilihan) {
                case 1:
                    informasiNomor(user);
                    break;
                case 2:
                    isiPulsa(user);
                    break;
                case 3:
                    riwayatTransaksi();
                    break;
            }
        } while (pilihan != 4);
    }

    // ================= FITUR =================
    void informasiNomor(User* user) {
        cout << "Nama: " << user->nama << endl;
        cout << "Nomor: " << user->nomor << endl;
        cout << "Pulsa: " << user->pulsa << endl;
    }

    void isiPulsa(User* user) {
        int jumlah;
        cout << "Masukkan jumlah pulsa: ";
        cin >> jumlah;
        cin.ignore();

        user->pulsa += jumlah;
        push(user);
        enqueue(user);

        cout << "Pulsa berhasil ditambahkan\n";
    }

    void riwayatTransaksi() {
        cout << "Menampilkan riwayat (simulasi)\n";
    }

    // ================= MAIN ENTRY =================
    void registerOrLogin() {
        string nomor;
        cout << "Masukkan nomor: ";
        cin >> nomor;
        cin.ignore();

        User* user = findUser(nomor);

        if (user == nullptr) {
            user = registerUser(nomor);
        } else {
            user = loginUser(nomor);
        }

        if (user != nullptr) {
            menu(user);
        }
    }
};

// ================= MAIN =================
int main() {
    Telekomunikasi telkom;
    telkom.registerOrLogin();
    return 0;
}