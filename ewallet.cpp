#include "ewallet.h"

// ===== INISIALISASI GLOBAL =====
User* headUser = nullptr;

// ===== FUNGSI DASAR =====
User* cariUser(string nama) {
    User* temp = headUser;
    while (temp != nullptr) {
        if (temp->nama == nama)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

void tambahTransaksi(User* user, string jenis, int nominal) {
    Transaksi* baru = new Transaksi;
    baru->jenis = jenis;
    baru->nominal = nominal;
    baru->next = nullptr;

    if (user->firstTransaksi == nullptr) {
        user->firstTransaksi = baru;
    } else {
        Transaksi* temp = user->firstTransaksi;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = baru;
    }
}

// ===== FITUR USER =====
void tambahUser() {
    string nama;
    cout << "Nama User : ";
    cin >> nama;

    if (cariUser(nama) != nullptr) {
        cout << "User sudah ada!\n";
        return;
    }

    User* baru = new User;
    baru->nama = nama;
    baru->saldo = 0;
    baru->firstTransaksi = nullptr;
    baru->next = headUser;
    headUser = baru;

    cout << "User berhasil ditambahkan!\n";
}

void hapusUser() {
    string nama;
    cout << "Nama User : ";
    cin >> nama;

    User* temp = headUser;
    User* prev = nullptr;

    while (temp != nullptr && temp->nama != nama) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    if (prev == nullptr)
        headUser = temp->next;
    else
        prev->next = temp->next;

    delete temp;
    cout << "User berhasil dihapus!\n";
}

// ===== FITUR SALDO =====
void topUp() {
    string nama;
    int nominal;
    cout << "Nama User : ";
    cin >> nama;

    User* user = cariUser(nama);
    if (user == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    cout << "Nominal Top Up : ";
    cin >> nominal;

    if (nominal <= 0) {
        cout << "Nominal tidak valid!\n";
        return;
    }

    user->saldo += nominal;
    tambahTransaksi(user, "Top Up", nominal);
    cout << "Top up berhasil!\n";
}

void tarikSaldo() {
    string nama;
    int nominal;
    cout << "Nama User : ";
    cin >> nama;

    User* user = cariUser(nama);
    if (user == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    cout << "Nominal Tarik : ";
    cin >> nominal;

    if (nominal <= 0 || user->saldo < nominal) {
        cout << "Saldo tidak cukup!\n";
        return;
    }

    user->saldo -= nominal;
    tambahTransaksi(user, "Tarik Saldo", nominal);
    cout << "Penarikan berhasil!\n";
}

void transfer() {
    string pengirim, penerima;
    int nominal;

    cout << "Pengirim : ";
    cin >> pengirim;
    cout << "Penerima : ";
    cin >> penerima;

    User* u1 = cariUser(pengirim);
    User* u2 = cariUser(penerima);

    if (u1 == nullptr || u2 == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    cout << "Nominal Transfer : ";
    cin >> nominal;

    if (nominal <= 0 || u1->saldo < nominal) {
        cout << "Transfer gagal!\n";
        return;
    }

    u1->saldo -= nominal;
    u2->saldo += nominal;

    tambahTransaksi(u1, "Transfer Keluar", nominal);
    tambahTransaksi(u2, "Transfer Masuk", nominal);

    cout << "Transfer berhasil!\n";
}

// ===== TAMPILAN =====
void cekSaldo() {
    string nama;
    cout << "Nama User : ";
    cin >> nama;

    User* user = cariUser(nama);
    if (user == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    cout << "Saldo " << user->nama << " : " << user->saldo << endl;
}

void riwayatUser() {
    string nama;
    cout << "Nama User : ";
    cin >> nama;

    User* user = cariUser(nama);
    if (user == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    Transaksi* t = user->firstTransaksi;
    if (t == nullptr) {
        cout << "Belum ada transaksi.\n";
        return;
    }

    cout << "Riwayat Transaksi:\n";
    while (t != nullptr) {
        cout << "- " << t->jenis << " : " << t->nominal << endl;
        t = t->next;
    }
}
