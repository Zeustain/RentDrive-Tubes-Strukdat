#include <iostream>
#include <string>
#include <limits>
#include "mll.h"
#include "bst.h"
#include "queue.h"
#include "stack.h"
#include "transaksi.h"
#include "statistik.h"
#include "dummy.h"

using namespace std;

// Validasi input angka agar program tidak error jika user memasukkan huruf
int bacaInt(string prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            // bersihkan sisa enter di buffer supaya getline() berikutnya tidak terlewati
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        } else {
            cout << "[!] Input harus berupa angka. Silakan coba lagi." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Membaca input string satu baris penuh (mendukung spasi) dan memastikan tidak kosong
string bacaString(string prompt) {
    string teks;
    while (true) {
        cout << prompt;
        getline(cin, teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "[!] Input tidak boleh kosong. Silakan coba lagi." << endl;
    }
}

// Menjeda layar sebelum kembali ke menu
void pauseLayar() {
    cout << "\nTekan ENTER untuk melanjutkan...";
    cin.get();
}

// Submenu 1: CRUD kategori dan unit kendaraan (MLL)
// I.S. list armada L terdefinisi
// F.S. data kategori/unit di L berubah sesuai menu yang dipilih
void menuArmada(ListKategori &L) {
    int pilih;
    do {
        cout << "\n=============================================" << endl;
        cout << "      KELOLA ARMADA & KATEGORI (MLL)         " << endl;
        cout << "=============================================" << endl;
        cout << "[1] Tampilkan Seluruh Armada & Kategori" << endl;
        cout << "[2] Tampilkan Unit per Kategori" << endl;
        cout << "[3] Tampilkan Unit yang Tersedia Saja" << endl;
        cout << "[4] Tambah Kategori Baru" << endl;
        cout << "[5] Tambah Unit Kendaraan Baru" << endl;
        cout << "[6] Ubah Harga Sewa Unit" << endl;
        cout << "[7] Ubah Status Unit (Tersedia / Disewa)" << endl;
        cout << "[8] Hapus Unit Kendaraan" << endl;
        cout << "[9] Hapus Kategori (Beserta Seluruh Unitnya)" << endl;
        cout << "[0] Kembali ke Menu Utama" << endl;
        cout << "---------------------------------------------" << endl;
        pilih = bacaInt("Pilih menu: ");

        if (pilih == 1) {
            viewAllArmada(L);
            pauseLayar();
        } else if (pilih == 2) {
            string kategori = bacaString("Masukkan nama kategori: ");
            viewUnitByKategori(L, kategori);
            pauseLayar();
        } else if (pilih == 3) {
            viewUnitTersedia(L);
            pauseLayar();
        } else if (pilih == 4) {
            string kategori = bacaString("Masukkan nama kategori baru: ");
            if (insertKategori(L, kategori)) {
                cout << "[+] Kategori '" << kategori << "' berhasil ditambahkan." << endl;
            } else {
                cout << "[!] Gagal: Kategori '" << kategori << "' sudah terdaftar." << endl;
            }
            pauseLayar();
        } else if (pilih == 5) {
            string kategori = bacaString("Masukkan nama kategori tujuan: ");
            DataUnit unitBaru;
            unitBaru.platNomor = bacaString("Masukkan plat nomor (contoh: R 4001 DA): ");
            unitBaru.merkNama = bacaString("Masukkan merk & nama kendaraan: ");
            unitBaru.tahun = bacaInt("Masukkan tahun produksi: ");
            unitBaru.hargaPerHari = bacaInt("Masukkan harga sewa per hari (Rp): ");
            unitBaru.status = "Tersedia"; // status awal unit baru

            if (insertUnit(L, kategori, unitBaru)) {
                cout << "[+] Unit '" << unitBaru.merkNama << "' (" << unitBaru.platNomor
                     << ") berhasil ditambahkan ke kategori '" << kategori << "'." << endl;
            } else {
                cout << "[!] Gagal: Kategori tidak ditemukan atau plat nomor sudah terdaftar." << endl;
            }
            pauseLayar();
        } else if (pilih == 6) {
            string plat = bacaString("Masukkan plat nomor unit: ");
            int hargaBaru = bacaInt("Masukkan harga sewa baru per hari (Rp): ");
            if (hargaBaru <= 0) {
                cout << "[!] Harga sewa harus lebih besar dari 0." << endl;
            } else if (updateHargaUnit(L, plat, hargaBaru)) {
                cout << "[+] Harga sewa unit '" << plat << "' berhasil diperbarui." << endl;
            } else {
                cout << "[!] Unit dengan plat '" << plat << "' tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih == 7) {
            string plat = bacaString("Masukkan plat nomor unit: ");
            // pakai pilihan angka agar format string status tidak typo
            cout << "Pilih status baru: [1] Tersedia  [2] Disewa" << endl;
            int opsiStatus = bacaInt("Pilihan status: ");
            string statusBaru = (opsiStatus == 1) ? "Tersedia" : (opsiStatus == 2 ? "Disewa" : "");

            if (statusBaru.empty()) {
                cout << "[!] Pilihan status tidak valid." << endl;
            } else if (updateStatusUnit(L, plat, statusBaru)) {
                cout << "[+] Status unit '" << plat << "' berhasil diubah menjadi '" << statusBaru << "'." << endl;
            } else {
                cout << "[!] Unit dengan plat '" << plat << "' tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih == 8) {
            string plat = bacaString("Masukkan plat nomor unit yang akan dihapus: ");
            if (deleteUnit(L, plat)) {
                cout << "[+] Unit '" << plat << "' berhasil dihapus." << endl;
            } else {
                cout << "[!] Unit dengan plat '" << plat << "' tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih == 9) {
            string kategori = bacaString("Masukkan nama kategori yang akan dihapus: ");
            if (deleteKategori(L, kategori)) {
                cout << "[+] Kategori '" << kategori << "' beserta seluruh unitnya berhasil dihapus." << endl;
            } else {
                cout << "[!] Kategori '" << kategori << "' tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih != 0) {
            cout << "[!] Pilihan menu tidak valid." << endl;
        }
    } while (pilih != 0);
}

// Submenu 2: CRUD dan traversal data member (BST)
// I.S. root BST member terdefinisi
// F.S. data member di BST berubah sesuai operasi yang dipilih
void menuMember(adrMember &root) {
    int pilih;
    do {
        cout << "\n=============================================" << endl;
        cout << "       KELOLA MEMBER / PELANGGAN (BST)       " << endl;
        cout << "=============================================" << endl;
        cout << "[1] Tampilkan Member - Inorder (Terurut ID)" << endl;
        cout << "[2] Tampilkan Member - Preorder" << endl;
        cout << "[3] Tampilkan Member - Postorder" << endl;
        cout << "[4] Tampilkan Member - Level Order" << endl;
        cout << "[5] Daftarkan Member Baru" << endl;
        cout << "[6] Ubah Data Member (Nama & No. Telp)" << endl;
        cout << "[7] Hapus Member Berdasarkan ID" << endl;
        cout << "[0] Kembali ke Menu Utama" << endl;
        cout << "---------------------------------------------" << endl;
        pilih = bacaInt("Pilih menu: ");

        if (pilih == 1) {
            cout << "\n--- Daftar Member (Inorder / Terurut ID) ---" << endl;
            if (root == Nil) cout << "Database member kosong." << endl;
            else inOrderMember(root);
            pauseLayar();
        } else if (pilih == 2) {
            cout << "\n--- Daftar Member (Preorder) ---" << endl;
            if (root == Nil) cout << "Database member kosong." << endl;
            else preOrderMember(root);
            pauseLayar();
        } else if (pilih == 3) {
            cout << "\n--- Daftar Member (Postorder) ---" << endl;
            if (root == Nil) cout << "Database member kosong." << endl;
            else postOrderMember(root);
            pauseLayar();
        } else if (pilih == 4) {
            cout << "\n--- Daftar Member (Level Order) ---" << endl;
            if (root == Nil) cout << "Database member kosong." << endl;
            else levelOrderMember(root);
            pauseLayar();
        } else if (pilih == 5) {
            DataMember memberBaru;
            memberBaru.idMember = bacaInt("Masukkan ID Member (angka unik): ");
            memberBaru.nama = bacaString("Masukkan nama lengkap: ");
            memberBaru.noTelp = bacaString("Masukkan nomor telepon: ");
            memberBaru.jumlahSewa = 0; // member baru mulai dari 0 kali sewa

            if (insertMember(root, memberBaru)) {
                cout << "[+] Member '" << memberBaru.nama << "' (ID: "
                     << memberBaru.idMember << ") berhasil didaftarkan." << endl;
            } else {
                cout << "[!] Gagal: ID Member " << memberBaru.idMember << " sudah terdaftar." << endl;
            }
            pauseLayar();
        } else if (pilih == 6) {
            int id = bacaInt("Masukkan ID Member yang ingin diubah: ");
            string namaBaru = bacaString("Masukkan nama baru: ");
            string telpBaru = bacaString("Masukkan nomor telepon baru: ");

            if (updateInfoMember(root, id, namaBaru, telpBaru)) {
                cout << "[+] Data member ID " << id << " berhasil diperbarui." << endl;
            } else {
                cout << "[!] Member dengan ID " << id << " tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih == 7) {
            int id = bacaInt("Masukkan ID Member yang akan dihapus: ");
            if (deleteMember(root, id)) {
                cout << "[+] Member dengan ID " << id << " berhasil dihapus dari BST." << endl;
            } else {
                cout << "[!] Member dengan ID " << id << " tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih != 0) {
            cout << "[!] Pilihan menu tidak valid." << endl;
        }
    } while (pilih != 0);
}

// Submenu 3: antrean booking (Queue), proses penyewaan, dan pengembalian unit
// I.S. keempat struktur data terdefinisi
// F.S. antrean, status unit, jumlah sewa, dan riwayat diperbarui sesuai transaksi
void menuAntreanSewa(ListKategori &L, adrMember root,
                     QueueBooking &Q, StackRiwayat &S) {
    int pilih;
    do {
        cout << "\n=============================================" << endl;
        cout << "     ANTREAN & PROSES PENYEWAAN (QUEUE)      " << endl;
        cout << "=============================================" << endl;
        cout << "[1] Tampilkan Daftar Antrean Booking" << endl;
        cout << "[2] Tambah Antrean Booking Baru (Enqueue)" << endl;
        cout << "[3] Proses Antrean Terdepan (Dequeue -> Sewa)" << endl;
        cout << "[4] Pengembalian Kendaraan" << endl;
        cout << "[0] Kembali ke Menu Utama" << endl;
        cout << "---------------------------------------------" << endl;
        pilih = bacaInt("Pilih menu: ");

        if (pilih == 1) {
            viewQueueBooking(Q);
            pauseLayar();
        } else if (pilih == 2) {
            string kode = bacaString("Masukkan kode booking (contoh: BK005): ");
            int idMember = bacaInt("Masukkan ID Member penyewa: ");
            string plat = bacaString("Masukkan plat nomor kendaraan pilihan: ");
            int lama = bacaInt("Masukkan lama sewa (hari): ");

            if (daftarBooking(L, root, Q, kode, idMember, plat, lama)) {
                cout << "[+] Booking '" << kode << "' berhasil masuk ke antrean." << endl;
            } else {
                cout << "[!] Booking gagal. Pastikan ID member valid, unit tersedia, dan lama sewa > 0." << endl;
            }
            pauseLayar();
        } else if (pilih == 3) {
            if (prosesAntreanTerdepan(L, root, Q, S)) {
                cout << "[+] Antrean terdepan berhasil diproses dan dicatat ke riwayat transaksi." << endl;
            } else {
                cout << "[!] Gagal memproses antrean (antrean kosong, stack penuh, atau unit sudah disewa)." << endl;
            }
            pauseLayar();
        } else if (pilih == 4) {
            string plat = bacaString("Masukkan plat nomor kendaraan yang dikembalikan: ");
            if (kembalikanKendaraan(L, plat)) {
                cout << "[+] Kendaraan '" << plat << "' berhasil dikembalikan (Status: Tersedia)." << endl;
            } else {
                cout << "[!] Gagal: Plat nomor tidak ditemukan atau kendaraan tidak sedang disewa." << endl;
            }
            pauseLayar();
        } else if (pilih != 0) {
            cout << "[!] Pilihan menu tidak valid." << endl;
        }
    } while (pilih != 0);
}

// Submenu 4: lihat riwayat transaksi, peek, dan undo transaksi terakhir (Stack)
// I.S. list armada, BST member, dan stack riwayat terdefinisi
// F.S. jika undo dijalankan, transaksi teratas dihapus serta status unit & jumlah sewa dipulihkan
void menuRiwayatUndo(ListKategori &L, adrMember root, StackRiwayat &S) {
    int pilih;
    do {
        cout << "\n=============================================" << endl;
        cout << "       RIWAYAT TRANSAKSI & UNDO (STACK)      " << endl;
        cout << "=============================================" << endl;
        cout << "[1] Tampilkan Semua Riwayat Transaksi (Terbaru -> Terlama)" << endl;
        cout << "[2] Intip Transaksi Terakhir (Peek)" << endl;
        cout << "[3] Batalkan / Undo Transaksi Terakhir (Pop)" << endl;
        cout << "[0] Kembali ke Menu Utama" << endl;
        cout << "---------------------------------------------" << endl;
        pilih = bacaInt("Pilih menu: ");

        if (pilih == 1) {
            viewStackRiwayat(S);
            pauseLayar();
        } else if (pilih == 2) {
            LogTransaksi teratas;
            if (peekRiwayat(S, teratas)) {
                cout << "\n--- Transaksi Terakhir (Top of Stack) ---" << endl;
                cout << "Kode Booking : " << teratas.kodeBooking << endl;
                cout << "ID Member    : " << teratas.idMember << endl;
                cout << "Nama Penyewa : " << teratas.namaPenyewa << endl;
                cout << "Plat Nomor   : " << teratas.platNomor << endl;
                cout << "Lama Sewa    : " << teratas.lamaSewa << " hari" << endl;
                cout << "Total Biaya  : Rp " << teratas.totalBiaya << endl;
            } else {
                cout << "[!] Riwayat transaksi masih kosong." << endl;
            }
            pauseLayar();
        } else if (pilih == 3) {
            if (undoTransaksiTerakhir(L, root, S)) {
                cout << "[+] Transaksi terakhir berhasil di-Undo (status unit & jumlah sewa dipulihkan)." << endl;
            } else {
                cout << "[!] Gagal Undo: Riwayat transaksi kosong." << endl;
            }
            pauseLayar();
        } else if (pilih != 0) {
            cout << "[!] Pilihan menu tidak valid." << endl;
        }
    } while (pilih != 0);
}

// Submenu 5: pencarian kendaraan (MLL) dan member (BST)
// I.S. list armada dan BST member terdefinisi
// F.S. menampilkan hasil pencarian ke layar
void menuPencarian(ListKategori L, adrMember root) {
    int pilih;
    do {
        cout << "\n=============================================" << endl;
        cout << "             PENCARIAN DATA (SEARCH)         " << endl;
        cout << "=============================================" << endl;
        cout << "[1] Cari Kendaraan Berdasarkan Plat Nomor" << endl;
        cout << "[2] Cari Kendaraan Berdasarkan Rentang Harga" << endl;
        cout << "[3] Cari Kendaraan Berdasarkan Kategori" << endl;
        cout << "[4] Cari Member Berdasarkan ID Member" << endl;
        cout << "[0] Kembali ke Menu Utama" << endl;
        cout << "---------------------------------------------" << endl;
        pilih = bacaInt("Pilih menu: ");

        if (pilih == 1) {
            string plat = bacaString("Masukkan plat nomor yang dicari: ");
            adrUnit hasil = findUnitByPlat(L, plat);
            if (hasil != Nil) {
                cout << "\n--- Kendaraan Ditemukan ---" << endl;
                cout << "Plat Nomor : " << hasil->info.platNomor << endl;
                cout << "Merk/Nama  : " << hasil->info.merkNama << endl;
                cout << "Tahun      : " << hasil->info.tahun << endl;
                cout << "Harga/Hari : Rp " << hasil->info.hargaPerHari << endl;
                cout << "Status     : " << hasil->info.status << endl;
            } else {
                cout << "[!] Kendaraan dengan plat '" << plat << "' tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih == 2) {
            int hargaMin = bacaInt("Masukkan harga minimum (Rp): ");
            int hargaMax = bacaInt("Masukkan harga maksimum (Rp): ");
            if (hargaMin > hargaMax) {
                cout << "[!] Harga minimum tidak boleh lebih besar dari harga maksimum." << endl;
            } else {
                searchUnitByRentangHarga(L, hargaMin, hargaMax);
            }
            pauseLayar();
        } else if (pilih == 3) {
            string kategori = bacaString("Masukkan nama kategori: ");
            viewUnitByKategori(L, kategori);
            pauseLayar();
        } else if (pilih == 4) {
            int id = bacaInt("Masukkan ID Member yang dicari: ");
            adrMember hasil = findMember(root, id);
            if (hasil != Nil) {
                cout << "\n--- Member Ditemukan ---" << endl;
                cout << "ID Member   : " << hasil->info.idMember << endl;
                cout << "Nama        : " << hasil->info.nama << endl;
                cout << "No. Telepon : " << hasil->info.noTelp << endl;
                cout << "Jumlah Sewa : " << hasil->info.jumlahSewa << "x" << endl;
            } else {
                cout << "[!] Member dengan ID " << id << " tidak ditemukan." << endl;
            }
            pauseLayar();
        } else if (pilih != 0) {
            cout << "[!] Pilihan menu tidak valid." << endl;
        }
    } while (pilih != 0);
}

// Program utama RentDrive
int main() {
    ListKategori listArmada;
    adrMember rootMember;
    QueueBooking antreanBooking;
    StackRiwayat riwayatTransaksi;

    // inisialisasi semua struktur data
    createListKategori(listArmada);
    createTreeMember(rootMember);
    createQueueBooking(antreanBooking);
    createStackRiwayat(riwayatTransaksi);

    // isi data dummy awal untuk mempermudah pengujian
    initDummyData(listArmada, rootMember, antreanBooking, riwayatTransaksi);

    int pilihanUtama;
    do {
        cout << "\n=============================================" << endl;
        cout << "    SISTEM PENYEWAAN KENDARAAN - RENTDRIVE   " << endl;
        cout << "=============================================" << endl;
        cout << "[1] Kelola Armada & Kategori     (MLL)" << endl;
        cout << "[2] Kelola Member / Pelanggan    (BST)" << endl;
        cout << "[3] Antrean & Proses Penyewaan   (Queue)" << endl;
        cout << "[4] Riwayat Transaksi & Undo     (Stack)" << endl;
        cout << "[5] Pencarian Data               (Search)" << endl;
        cout << "[6] Laporan & Statistik Rental   (Statistika)" << endl;
        cout << "[0] Keluar" << endl;
        cout << "=============================================" << endl;
        pilihanUtama = bacaInt("Pilih menu utama: ");

        switch (pilihanUtama) {
            case 1:
                menuArmada(listArmada);
                break;
            case 2:
                menuMember(rootMember);
                break;
            case 3:
                menuAntreanSewa(listArmada, rootMember, antreanBooking, riwayatTransaksi);
                break;
            case 4:
                menuRiwayatUndo(listArmada, rootMember, riwayatTransaksi);
                break;
            case 5:
                menuPencarian(listArmada, rootMember);
                break;
            case 6:
                tampilkanLaporanStatistik(listArmada, rootMember, antreanBooking, riwayatTransaksi);
                pauseLayar();
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan sistem RentDrive." << endl;
                break;
            default:
                cout << "[!] Pilihan tidak valid. Silakan pilih angka 0-6." << endl;
                break;
        }
    } while (pilihanUtama != 0);

    return 0;
}