#include "ewallet.h"

int main() {
    int pilih;

    do {
        cout << "\n=== E-WALLET MULTILIST ===\n";
        cout << "1. Tambah User\n";
        cout << "2. Top Up\n";
        cout << "3. Tarik Saldo\n";
        cout << "4. Transfer\n";
        cout << "5. Cek Saldo\n";
        cout << "6. Riwayat Transaksi\n";
        cout << "7. Hapus User\n";
        cout << "0. Keluar\n";
        cout << "Pilih : ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                tambahUser();
                break;
            case 2:
                topUp();
                break;
            case 3:
                tarikSaldo();
                break;
            case 4:
                transfer();
                break;
            case 5:
                cekSaldo();
                break;
            case 6:
                riwayatUser();
                break;
            case 7:
                hapusUser();
                break;
        }
    } while (pilih != 0);

    return 0;
}
