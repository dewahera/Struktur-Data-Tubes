#ifndef EWALLET_H_INCLUDED
#define EWALLET_H_INCLUDED

#include <iostream>
using namespace std;

// ===== STRUCT =====
struct Transaksi {
    string jenis;
    int nominal;
    Transaksi* next;
};

struct User {
    string nama;
    int saldo;
    Transaksi* firstTransaksi;
    User* next;
};

// ===== GLOBAL =====
extern User* headUser;

// ===== PROTOTYPE FUNGSI =====
User* cariUser(string nama);
void tambahUser();
void hapusUser();
void topUp();
void tarikSaldo();
void transfer();
void cekSaldo();
void riwayatUser();

#endif // EWALLET_H_INCLUDED
