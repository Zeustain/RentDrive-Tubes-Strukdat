#include "dummy.h"

void initDummyData(ListKategori &L, adrMember &root, QueueBooking &Q, StackRiwayat &S) {
    insertKategori(L, "Mobil MPV");
    insertKategori(L, "Mobil SUV");
    insertKategori(L, "Motor Matic");

    insertUnit(L, "Mobil MPV", {"R 1001 AA", "Toyota Avanza", 2022, 350000, "Tersedia"});
    insertUnit(L, "Mobil MPV", {"R 1002 AB", "Mitsubishi Xpander", 2023, 400000, "Disewa"});
    insertUnit(L, "Mobil MPV", {"R 1003 AC", "Daihatsu Xenia", 2021, 300000, "Tersedia"});

    insertUnit(L, "Mobil SUV", {"R 2001 BA", "Toyota Fortuner", 2023, 850000, "Tersedia"});
    insertUnit(L, "Mobil SUV", {"R 2002 BB", "Honda HR-V", 2022, 550000, "Disewa"});

    insertUnit(L, "Motor Matic", {"R 3001 CA", "Honda Vario 160", 2023, 100000, "Tersedia"});
    insertUnit(L, "Motor Matic", {"R 3002 CB", "Yamaha NMAX", 2024, 130000, "Tersedia"});

    insertMember(root, {104, "Dimas Pratama", "081234567804", 3});
    insertMember(root, {102, "Andi Wijaya", "081234567802", 5});
    insertMember(root, {106, "Dewi Lestari", "081234567806", 2});
    insertMember(root, {101, "Raka Saputra", "081234567801", 1});
    insertMember(root, {103, "Budi Santoso", "081234567803", 0});
    insertMember(root, {105, "Citra Kirana", "081234567805", 2});
    insertMember(root, {107, "Fajar Nugroho", "081234567807", 4});

    pushRiwayat(S, {"BK001", 102, "Andi Wijaya", "R 1002 AB", 2, 800000});
    pushRiwayat(S, {"BK002", 106, "Dewi Lestari", "R 2002 BB", 3, 1650000});

    enqueueBooking(Q, {"BK003", 103, "Budi Santoso", "R 1001 AA", 2});
    enqueueBooking(Q, {"BK004", 105, "Citra Kirana", "R 3002 CB", 3});
}