#include "mll.h"
#include "bst.h"
#include "queue.h"
#include "stack.h"
#include "transaksi.h"
#include <iostream>
using namespace std;

bool daftarBooking(ListKategori L, adrMember root, QueueBooking &Q, string kodeBooking, int idMember, string platPilihan, int lamaSewa)
{
    // I.S. Sistem memiliki data armada, member, dan antrean booking.
    // F.S. Booking ditambahkan ke antrean jika semua data dan lama sewa valid.
    adrMember member = findMember(root, idMember);
    if (member == Nil) {
        return false;
    }

    adrUnit unit = findUnitByPlat(L, platPilihan);
    if (unit == Nil || unit->info.status != "Tersedia" || lamaSewa <= 0) {
        return false;
    }

    DataBooking booking;
    booking.kodeBooking = kodeBooking;
    booking.idMember = idMember;
    booking.namaPenyewa = member->info.nama;
    booking.platPilihan = platPilihan;
    booking.lamaSewa = lamaSewa;

    enqueueBooking(Q, booking);
    return true;
}
bool prosesAntreanTerdepan(ListKategori &L, adrMember root,QueueBooking &Q, StackRiwayat &S)
{
    // I.S. Antrean dan riwayat transaksi mungkin berisi data.
    // F.S. Booking terdepan diproses menjadi transaksi atau dibatalkan karena bentrok/tidak valid.
    if (isEmptyQueue(Q) || isFullStack(S)) {
        return false;
    }

    DataBooking booking;
    if (!dequeueBooking(Q, booking)) {
        return false;
    }

    adrUnit unit = findUnitByPlat(L, booking.platPilihan);
    if (unit == Nil || unit->info.status != "Tersedia") {
        cout << "Proses sewa gagal: kendaraan " << booking.platPilihan
             << " tidak tersedia." << endl;
        return false;
    }

    adrMember member = findMember(root, booking.idMember);
    if (member == Nil) {
        cout << "Proses sewa gagal: member tidak ditemukan." << endl;
        return false;
    }

    if (!updateStatusUnit(L, booking.platPilihan, "Disewa")) {
        return false;
    }
    if (!updateJumlahSewa(root, booking.idMember, 1)) {
        updateStatusUnit(L, booking.platPilihan, "Tersedia");
        return false;
    }

    LogTransaksi log;
    log.kodeBooking = booking.kodeBooking;
    log.idMember = booking.idMember;
    log.namaPenyewa = booking.namaPenyewa;
    log.platNomor = booking.platPilihan;
    log.lamaSewa = booking.lamaSewa;
    log.totalBiaya = booking.lamaSewa * unit->info.hargaPerHari;

    if (!pushRiwayat(S, log)) {
        updateStatusUnit(L, booking.platPilihan, "Tersedia");
        updateJumlahSewa(root, booking.idMember, -1);
        return false;
    }

    return true;
}
bool kembalikanKendaraan(ListKategori &L, string platNomor)
{
    // I.S. Armada berisi data unit dan status kendaraan diketahui.
    // F.S. Unit yang berstatus Disewa dikembalikan menjadi Tersedia.
    adrUnit unit = findUnitByPlat(L, platNomor);
    if (unit == Nil || unit->info.status != "Disewa") {
        return false;
    }

    return updateStatusUnit(L, platNomor, "Tersedia");
}
bool undoTransaksiTerakhir(ListKategori &L, adrMember root, StackRiwayat &S)
{
    // I.S. Stack riwayat berisi log transaksi terakhir.
    // F.S. Log terakhir dihapus dan status unit serta jumlah sewa dibalik.
    LogTransaksi logKeluar;
    if (!popRiwayat(S, logKeluar)) {
        return false;
    }

    adrUnit unit = findUnitByPlat(L, logKeluar.platNomor);
    if (unit != Nil) {
        updateStatusUnit(L, logKeluar.platNomor, "Tersedia");
    }
    updateJumlahSewa(root, logKeluar.idMember, -1);

    return true;
}
