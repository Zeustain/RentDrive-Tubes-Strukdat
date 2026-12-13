#include <include/stack.h>
#include <iostream>
using namespace std;

void createStackRiwayat(StackRiwayat &S)
{
    S.top = -1;
}

bool isEmptyStack(StackRiwayat S)
{
    return S.top == -1;
}

bool isFullStack(StackRiwayat S)
{
    return S.top >= MAX_STACK - 1;
}

bool pushRiwayat(StackRiwayat &S, LogTransaksi log)
{
    if (isFullStack(S)) {
        return false;
    }

    S.top++;
    S.data[S.top] = log;
    return true;
}

bool popRiwayat(StackRiwayat &S, LogTransaksi &logKeluar)
{
    if (isEmptyStack(S)) {
        return false;
    }

    logKeluar = S.data[S.top];
    S.top--;
    return true;
}

bool peekRiwayat(StackRiwayat S, LogTransaksi &logTeratas)
{
    if (isEmptyStack(S)) {
        return false;
    }

    logTeratas = S.data[S.top];
    return true;
}

void viewStackRiwayat(StackRiwayat S)
{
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
    if (S.top < 0) {
        return 0;
    }

    return S.top + 1;
}

long long sumTotalPendapatan(StackRiwayat S)
{
    long long total = 0;

    if (S.top < 0) {
        return total;
    }

    for (int i = 0; i <= S.top; i++) {
        total += S.data[i].totalBiaya;
    }

    return total;
}