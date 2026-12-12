#include "statistik.h"
#include <iomanip>

void tampilkanLaporanStatistik(ListKategori L, adrMember root, QueueBooking Q, StackRiwayat S) {
    int totalUnit = countTotalUnit(L);
    int unitTersedia = countUnitByStatus(L, "Tersedia");
    int unitDisewa = countUnitByStatus(L, "Disewa");
    double rataHarga = getRataRataHargaSemua(L);

    adrUnit termurah = Nil;
    adrUnit termahal = Nil;
    getMinMaxHargaUnit(L, termurah, termahal);

    int totalMember = countTotalMember(root);
    adrMember minMember = findMinIdMember(root);
    adrMember maxMember = findMaxIdMember(root);
    adrMember memberLoyal = findMemberTerloyal(root);

    int jumlahAntrean = countAntrean(Q);
    int totalTransaksi = countTotalTransaksi(S);
    long long totalPendapatan = sumTotalPendapatan(S);

    cout << "\n============================================================" << endl;
    cout << "             LAPORAN & STATISTIK RENTAL RENTDRIVE           " << endl;
    cout << "============================================================" << endl;

    cout << "\n[A] STATISTIK ARMADA KENDARAAN (MLL)" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << "Total Seluruh Unit       : " << totalUnit << " unit" << endl;
    cout << "Unit Tersedia            : " << unitTersedia << " unit" << endl;
    cout << "Unit Sedang Disewa       : " << unitDisewa << " unit" << endl;
    cout << "Rata-rata Harga Sewa     : Rp " << fixed << setprecision(2) << rataHarga << " / hari" << endl;

    if (termurah != Nil) {
        cout << "Unit Termurah (Min)      : " << termurah->info.merkNama
             << " (" << termurah->info.platNomor << ") - Rp "
             << termurah->info.hargaPerHari << " / hari" << endl;
    } else {
        cout << "Unit Termurah (Min)      : -" << endl;
    }

    if (termahal != Nil) {
        cout << "Unit Termahal (Max)      : " << termahal->info.merkNama
             << " (" << termahal->info.platNomor << ") - Rp "
             << termahal->info.hargaPerHari << " / hari" << endl;
    } else {
        cout << "Unit Termahal (Max)      : -" << endl;
    }

    cout << "\n--- Rincian Statistik per Kategori ---" << endl;
    viewStatistikPerKategori(L);

    cout << "\n[B] STATISTIK MEMBER / PELANGGAN (BST)" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << "Total Member Terdaftar   : " << totalMember << " orang" << endl;

    if (minMember != Nil) {
        cout << "ID Member Terkecil (Min) : " << minMember->info.idMember
             << " - " << minMember->info.nama << endl;
    } else {
        cout << "ID Member Terkecil (Min) : -" << endl;
    }

    if (maxMember != Nil) {
        cout << "ID Member Terbesar (Max) : " << maxMember->info.idMember
             << " - " << maxMember->info.nama << endl;
    } else {
        cout << "ID Member Terbesar (Max) : -" << endl;
    }

    if (memberLoyal != Nil) {
        cout << "Member Terloyal          : " << memberLoyal->info.nama
             << " (ID: " << memberLoyal->info.idMember << ", "
             << memberLoyal->info.jumlahSewa << "x sewa)" << endl;
    } else {
        cout << "Member Terloyal          : -" << endl;
    }

    cout << "\n[C] STATISTIK ANTREAN & TRANSAKSI (QUEUE & STACK)" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << "Antrean Menunggu (Queue) : " << jumlahAntrean << " pesanan" << endl;
    cout << "Total Transaksi (Stack)  : " << totalTransaksi << " transaksi" << endl;
    cout << "Total Estimasi Pendapatan: Rp " << totalPendapatan << endl;
    cout << "============================================================" << endl;
}