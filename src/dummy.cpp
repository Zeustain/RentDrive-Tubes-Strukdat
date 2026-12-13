#include "dummy.h"

// Mengisi data awal untuk pengujian sistem (MLL, BST, Stack, dan Queue)
// I.S. keempat struktur data sudah dibuat dalam kondisi kosong
// F.S. seluruh struktur data terisi data dummy yang saling sinkron
void initDummyData(ListKategori &L, adrMember &root,
                   QueueBooking &Q, StackRiwayat &S) {
    // kategori kendaraan (parent MLL)
    insertKategori(L, "Mobil MPV");
    insertKategori(L, "Mobil SUV");
    insertKategori(L, "Motor Matic");

    // unit kendaraan per kategori (child MLL)
    insertUnit(L, "Mobil MPV", {"R 1001 AA", "Toyota Avanza", 2022, 350000, "Tersedia"});
    insertUnit(L, "Mobil MPV", {"R 1002 AB", "Mitsubishi Xpander", 2023, 400000, "Disewa"});
    insertUnit(L, "Mobil MPV", {"R 1003 AC", "Daihatsu Xenia", 2021, 300000, "Tersedia"});

    insertUnit(L, "Mobil SUV", {"R 2001 BA", "Toyota Fortuner", 2023, 850000, "Tersedia"});
    insertUnit(L, "Mobil SUV", {"R 2002 BB", "Honda HR-V", 2022, 550000, "Disewa"});

    insertUnit(L, "Motor Matic", {"R 3001 CA", "Honda Vario 160", 2023, 100000, "Tersedia"});
    insertUnit(L, "Motor Matic", {"R 3002 CB", "Yamaha NMAX", 2024, 130000, "Tersedia"});

    // data member (BST), dimulai dari ID tengah (104) agar tree seimbang
    insertMember(root, {104, "Dimas Pratama", "081234567804", 3});
    insertMember(root, {102, "Andi Wijaya", "081234567802", 5});
    insertMember(root, {106, "Dewi Lestari", "081234567806", 2});
    insertMember(root, {101, "Raka Saputra", "081234567801", 1});
    insertMember(root, {103, "Budi Santoso", "081234567803", 0});
    insertMember(root, {105, "Citra Kirana", "081234567805", 2});
    insertMember(root, {107, "Fajar Nugroho", "081234567807", 4});

    // riwayat transaksi awal (Stack), disesuaikan dengan 2 unit berstatus "Disewa"
    pushRiwayat(S, {"BK001", 102, "Andi Wijaya", "R 1002 AB", 2, 800000});
    pushRiwayat(S, {"BK002", 106, "Dewi Lestari", "R 2002 BB", 3, 1650000});

    // antrean booking awal (Queue) untuk unit yang masih "Tersedia"
    enqueueBooking(Q, {"BK003", 103, "Budi Santoso", "R 1001 AA", 2});
    enqueueBooking(Q, {"BK004", 105, "Citra Kirana", "R 3002 CB", 3});
}