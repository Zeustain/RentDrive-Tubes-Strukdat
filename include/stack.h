#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>

using namespace std;

const int MAX_STACK = 100;

struct LogTransaksi {
    string kodeBooking;
    int idMember;
    string namaPenyewa;
    string platNomor;
    int lamaSewa;
    int totalBiaya;
};

struct StackRiwayat {
    LogTransaksi data[MAX_STACK];
    int top;
};

void createStackRiwayat(StackRiwayat &S);
bool isEmptyStack(StackRiwayat S);
bool isFullStack(StackRiwayat S);
bool pushRiwayat(StackRiwayat &S, LogTransaksi log);
bool popRiwayat(StackRiwayat &S, LogTransaksi &logKeluar);
bool peekRiwayat(StackRiwayat S, LogTransaksi &logTeratas);
void viewStackRiwayat(StackRiwayat S);
int countTotalTransaksi(StackRiwayat S);
long long sumTotalPendapatan(StackRiwayat S);

#endif