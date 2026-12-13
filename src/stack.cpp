#include "stack.h"
#include <iostream>
using namespace std;

void createStackRiwayat(StackRiwayat &S)
{
    // I.S. Stack mungkin berisi riwayat lama.
    // F.S. Stack diinisialisasi dalam keadaan kosong.
    S.top = -1;
}

bool isEmptyStack(StackRiwayat S)
{
    // I.S. Stack tersedia.
    // F.S. Mengembalikan true jika Stack tidak memiliki elemen.
    return S.top == -1;
}

bool isFullStack(StackRiwayat S)
{
    // I.S. Stack tersedia.
    // F.S. Mengembalikan true jika kapasitas maksimum Stack tercapai.
    return S.top >= MAX_STACK - 1;
}

bool pushRiwayat(StackRiwayat &S, LogTransaksi log)
{
    // I.S. Stack belum penuh atau mungkin penuh.
    // F.S. Log ditambahkan pada posisi paling atas jika ada kapasitas.
    if (isFullStack(S)) {
        return false;
    }

    S.top++;
    S.data[S.top] = log;
    return true;
}

bool popRiwayat(StackRiwayat &S, LogTransaksi &logKeluar)
{
    // I.S. Stack mungkin kosong atau berisi riwayat.
    // F.S. Log teratas dipindahkan ke logKeluar dan dihapus dari Stack.
    if (isEmptyStack(S)) {
        return false;
    }

    logKeluar = S.data[S.top];
    S.top--;
    return true;
}

bool peekRiwayat(StackRiwayat S, LogTransaksi &logTeratas)
{
    // I.S. Stack mungkin kosong atau berisi riwayat.
    // F.S. Log teratas disalin ke logTeratas tanpa menghapusnya.
    if (isEmptyStack(S)) {
        return false;
    }

    logTeratas = S.data[S.top];
    return true;
}

void viewStackRiwayat(StackRiwayat S)
{
    // I.S. Stack mungkin kosong atau berisi riwayat.
    // F.S. Seluruh riwayat ditampilkan dari transaksi terbaru ke terlama.
    if (isEmptyStack(S)) {
        cout << "Riwayat transaksi kosong" << endl;
        return;
    }

    cout << "Riwayat transaksi (terbaru ke terlama):" << endl;

    int nomor = 1;
    for (int i = S.top; i >= 0; i--) {
        cout << nomor << ". "
             << "Pelanggan: " << S.data[i].namaPenyewa
             << " | kode booking: " << S.data[i].kodeBooking
             << " | Total: " << S.data[i].totalBiaya << endl;
        nomor++;
    }
}

int countTotalTransaksi(StackRiwayat S)
{
    // I.S. Stack tersedia.
    // F.S. Mengembalikan jumlah log transaksi dalam Stack.
    if (S.top < 0) {
        return 0;
    }

    return S.top + 1;
}

long long sumTotalPendapatan(StackRiwayat S)
{
    // I.S. Stack tersedia.
    // F.S. Mengembalikan akumulasi totalBiaya seluruh transaksi.
    long long total = 0;

    if (S.top < 0) {
        return total;
    }

    for (int i = 0; i <= S.top; i++) {
        total += S.data[i].totalBiaya;
    }

    return total;
}