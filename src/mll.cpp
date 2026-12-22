#include "mll.h"
#include <iomanip>

// Menginisialisasi list kategori dalam kondisi kosong
// I.S. sembarang
// F.S. L terbentuk sebagai list kategori kosong dengan L.first bernilai Nil
void createListKategori(ListKategori &L) {
    L.first = Nil;
}

// Membuat node kategori baru (parent) di memori
// I.S. namaKategori terdefinisi
// F.S. mengembalikan alamat node ElmKategori baru dengan nextKategori dan firstUnit bernilai Nil
adrKategori alokasiKategori(string namaKategori) {
    adrKategori P = new ElmKategori;
    P->namaKategori = namaKategori;
    P->nextKategori = Nil;
    P->firstUnit = Nil;
    return P;
}

// Membuat node unit kendaraan baru (child) di memori
// I.S. data unit kendaraan terdefinisi
// F.S. mengembalikan alamat node ElmUnit baru dengan info berisi data dan nextUnit bernilai Nil
adrUnit alokasiUnit(DataUnit data) {
    adrUnit P = new ElmUnit;
    P->info = data;
    P->nextUnit = Nil;
    return P;
}

// Mencari node kategori berdasarkan nama kategori
// I.S. list L dan namaKategori terdefinisi (bisa kosong atau berisi)
// F.S. mengembalikan alamat node kategori jika ditemukan, atau Nil jika tidak ditemukan tanpa mengubah L
adrKategori findKategori(ListKategori L, string namaKategori) {
    adrKategori P = L.first;
    while (P != Nil) {
        if (P->namaKategori == namaKategori) {
            return P;
        }
        P = P->nextKategori;
    }
    return Nil;
}

// Mencari node unit kendaraan berdasarkan plat nomor di seluruh kategori
// I.S. list L dan platNomor terdefinisi (bisa kosong atau berisi)
// F.S. mengembalikan alamat node unit jika ditemukan, atau Nil jika tidak ditemukan tanpa mengubah L
adrUnit findUnitByPlat(ListKategori L, string platNomor) {
    adrKategori K = L.first;
    while (K != Nil) {
        adrUnit U = K->firstUnit;
        while (U != Nil) {
            if (U->info.platNomor == platNomor) {
                return U;
            }
            U = U->nextUnit;
        }
        K = K->nextKategori;
    }
    return Nil;
}

// Menambahkan kategori baru di akhir list kategori dengan validasi keunikan nama
// I.S. list L dan namaKategori terdefinisi
// F.S. kategori baru ditambahkan di akhir L dan mengembalikan true; jika sudah ada, L tidak berubah dan mengembalikan false
bool insertKategori(ListKategori &L, string namaKategori) {
    // cek duplikasi nama kategori sebelum alokasi node baru
    if (findKategori(L, namaKategori) != Nil) {
        return false;
    }

    adrKategori P = alokasiKategori(namaKategori);
    if (L.first == Nil) {
        L.first = P;
    } else {
        adrKategori last = L.first;
        while (last->nextKategori != Nil) {
            last = last->nextKategori;
        }
        last->nextKategori = P;
    }
    return true;
}

// Menambahkan unit kendaraan baru ke akhir daftar unit pada kategori tujuan
// I.S. list L, namaKategori, dan data unit terdefinisi (status kosong akan diisi "Tersedia")
// F.S. unit baru ditambahkan dan mengembalikan true; jika kategori tidak ada atau plat duplikat, L tidak berubah dan mengembalikan false
bool insertUnit(ListKategori &L, string namaKategori, DataUnit data) {
    // validasi keberadaan kategori dan keunikan plat nomor di seluruh armada
    adrKategori K = findKategori(L, namaKategori);
    if (K == Nil) {
        return false;
    }

    if (findUnitByPlat(L, data.platNomor) != Nil) {
        return false;
    }

    if (data.status.empty()) {
        data.status = "Tersedia";
    }

    adrUnit U = alokasiUnit(data);
    if (K->firstUnit == Nil) {
        K->firstUnit = U;
    } else {
        adrUnit lastU = K->firstUnit;
        while (lastU->nextUnit != Nil) {
            lastU = lastU->nextUnit;
        }
        lastU->nextUnit = U;
    }
    return true;
}

// Menampilkan seluruh kategori beserta daftar unit kendaraan di dalamnya
// I.S. list L terdefinisi (bisa kosong atau berisi)
// F.S. seluruh data kategori dan unit kendaraan tampil di layar tanpa mengubah L
void viewAllArmada(ListKategori L) {
    if (L.first == Nil) {
        cout << "Belum ada data kategori maupun armada kendaraan.\n";
        return;
    }

    adrKategori K = L.first;
    int noKategori = 1;
    while (K != Nil) {
        cout << "\n[" << noKategori++ << "] Kategori: " << K->namaKategori << "\n";
        cout << string(72, '-') << "\n";

        if (K->firstUnit == Nil) {
            cout << "    (Belum ada unit kendaraan pada kategori ini)\n";
        } else {
            cout << left
                 << setw(5)  << "No"
                 << setw(14) << "Plat Nomor"
                 << setw(22) << "Merk / Nama"
                 << setw(8)  << "Tahun"
                 << setw(13) << "Harga/Hari"
                 << setw(10) << "Status" << "\n";
            cout << string(72, '-') << "\n";

            adrUnit U = K->firstUnit;
            int noUnit = 1;
            while (U != Nil) {
                cout << left
                     << setw(5)  << noUnit++
                     << setw(14) << U->info.platNomor
                     << setw(22) << U->info.merkNama
                     << setw(8)  << U->info.tahun
                     << "Rp" << setw(11) << U->info.hargaPerHari
                     << setw(10) << U->info.status << "\n";
                U = U->nextUnit;
            }
        }
        K = K->nextKategori;
    }
}

// Menampilkan daftar seluruh unit kendaraan pada kategori tertentu
// I.S. list L dan namaKategori terdefinisi
// F.S. daftar unit pada kategori tersebut tampil di layar (atau pesan jika tidak ditemukan/kosong) tanpa mengubah L
void viewUnitByKategori(ListKategori L, string namaKategori) {
    adrKategori K = findKategori(L, namaKategori);
    if (K == Nil) {
        cout << "Kategori \"" << namaKategori << "\" tidak ditemukan.\n";
        return;
    }

    cout << "\nDaftar Unit Kategori: " << K->namaKategori << "\n";
    cout << string(72, '-') << "\n";

    if (K->firstUnit == Nil) {
        cout << "Belum ada unit kendaraan pada kategori ini.\n";
        return;
    }

    cout << left
         << setw(5)  << "No"
         << setw(14) << "Plat Nomor"
         << setw(22) << "Merk / Nama"
         << setw(8)  << "Tahun"
         << setw(13) << "Harga/Hari"
         << setw(10) << "Status" << "\n";
    cout << string(72, '-') << "\n";

    adrUnit U = K->firstUnit;
    int noUnit = 1;
    while (U != Nil) {
        cout << left
             << setw(5)  << noUnit++
             << setw(14) << U->info.platNomor
             << setw(22) << U->info.merkNama
             << setw(8)  << U->info.tahun
             << "Rp" << setw(11) << U->info.hargaPerHari
             << setw(10) << U->info.status << "\n";
        U = U->nextUnit;
    }
}

// Menampilkan seluruh unit kendaraan yang berstatus "Tersedia" dari semua kategori
// I.S. list L terdefinisi (bisa kosong atau berisi)
// F.S. seluruh unit berstatus "Tersedia" tampil di layar (atau pesan jika tidak ada) tanpa mengubah L
void viewUnitTersedia(ListKategori L) {
    cout << "\nDaftar Unit Kendaraan Tersedia:\n";
    cout << string(86, '-') << "\n";
    cout << left
         << setw(5)  << "No"
         << setw(15) << "Kategori"
         << setw(14) << "Plat Nomor"
         << setw(22) << "Merk / Nama"
         << setw(8)  << "Tahun"
         << setw(13) << "Harga/Hari" << "\n";
    cout << string(86, '-') << "\n";

    adrKategori K = L.first;
    int no = 1;
    bool ada = false;

    while (K != Nil) {
        adrUnit U = K->firstUnit;
        while (U != Nil) {
            if (U->info.status == "Tersedia") {
                ada = true;
                cout << left
                     << setw(5)  << no++
                     << setw(15) << K->namaKategori
                     << setw(14) << U->info.platNomor
                     << setw(22) << U->info.merkNama
                     << setw(8)  << U->info.tahun
                     << "Rp" << setw(11) << U->info.hargaPerHari << "\n";
            }
            U = U->nextUnit;
        }
        K = K->nextKategori;
    }

    if (!ada) {
        cout << "Tidak ada unit kendaraan yang berstatus Tersedia saat ini.\n";
    }
}

// Memperbarui harga sewa per hari suatu unit berdasarkan plat nomor
// I.S. list L, platNomor, dan hargaBaru terdefinisi
// F.S. hargaPerHari unit diperbarui dan mengembalikan true; jika hargaBaru <= 0 atau unit tidak ada, L tidak berubah dan mengembalikan false
bool updateHargaUnit(ListKategori &L, string platNomor, int hargaBaru) {
    if (hargaBaru <= 0) {
        return false;
    }

    adrUnit U = findUnitByPlat(L, platNomor);
    if (U == Nil) {
        return false;
    }

    U->info.hargaPerHari = hargaBaru;
    return true;
}

// Memperbarui status ketersediaan unit kendaraan berdasarkan plat nomor
// I.S. list L, platNomor, dan statusBaru terdefinisi
// F.S. status unit diperbarui dan mengembalikan true; jika statusBaru bukan "Tersedia"/"Disewa" atau unit tidak ada, L tidak berubah dan mengembalikan false
bool updateStatusUnit(ListKategori &L, string platNomor, string statusBaru) {
    if (statusBaru != "Tersedia" && statusBaru != "Disewa") {
        return false;
    }

    adrUnit U = findUnitByPlat(L, platNomor);
    if (U == Nil) {
        return false;
    }

    U->info.status = statusBaru;
    return true;
}

// Menghapus node unit berdasarkan plat nomor (awal, tengah, atau akhir) dan mendealokasi memorinya
// I.S. list L dan platNomor terdefinisi
// F.S. node unit dilepas lalu di-delete dan mengembalikan true; jika unit tidak ditemukan, L tidak berubah dan mengembalikan false
bool deleteUnit(ListKategori &L, string platNomor) {
    adrKategori K = L.first;
    while (K != Nil) {
        adrUnit prev = Nil;
        adrUnit curr = K->firstUnit;

        while (curr != Nil) {
            if (curr->info.platNomor == platNomor) {
                // kasus 1: unit berada di awal list (firstUnit)
                if (prev == Nil) {
                    K->firstUnit = curr->nextUnit;
                }
                // kasus 2: unit berada di tengah atau akhir list
                else {
                    prev->nextUnit = curr->nextUnit;
                }
                curr->nextUnit = Nil;
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->nextUnit;
        }
        K = K->nextKategori;
    }
    return false;
}

// Menghapus kategori beserta seluruh unit di dalamnya untuk mencegah memory leak
// I.S. list L dan namaKategori terdefinisi
// F.S. seluruh node unit (child) dan node kategori (parent) dilepas lalu di-delete dan mengembalikan true; jika tidak ditemukan, L tidak berubah dan mengembalikan false
bool deleteKategori(ListKategori &L, string namaKategori) {
    adrKategori prevK = Nil;
    adrKategori currK = L.first;

    while (currK != Nil) {
        if (currK->namaKategori == namaKategori) {
            // dealokasi seluruh node child unit terlebih dahulu agar tidak terjadi memory leak
            adrUnit currU = currK->firstUnit;
            while (currU != Nil) {
                adrUnit hapusU = currU;
                currU = currU->nextUnit;
                hapusU->nextUnit = Nil;
                delete hapusU;
            }
            currK->firstUnit = Nil;

            // lepas dan dealokasi node parent kategori
            if (prevK == Nil) {
                L.first = currK->nextKategori;
            } else {
                prevK->nextKategori = currK->nextKategori;
            }
            currK->nextKategori = Nil;
            delete currK;
            return true;
        }
        prevK = currK;
        currK = currK->nextKategori;
    }
    return false;
}

// Mencari dan menampilkan unit kendaraan dalam rentang harga inklusif [hargaMin, hargaMax]
// I.S. list L, hargaMin, dan hargaMax terdefinisi
// F.S. daftar unit yang sesuai rentang harga tampil di layar (atau pesan jika rentang tidak valid/kosong) tanpa mengubah L
void searchUnitByRentangHarga(ListKategori L, int hargaMin, int hargaMax) {
    if (hargaMin > hargaMax) {
        cout << "Rentang harga tidak valid (harga minimum lebih besar dari maksimum).\n";
        return;
    }

    cout << "\nHasil Pencarian Unit (Rp" << hargaMin << " - Rp" << hargaMax << " / hari):\n";
    cout << string(96, '-') << "\n";
    cout << left
         << setw(5)  << "No"
         << setw(15) << "Kategori"
         << setw(14) << "Plat Nomor"
         << setw(22) << "Merk / Nama"
         << setw(8)  << "Tahun"
         << setw(13) << "Harga/Hari"
         << setw(10) << "Status" << "\n";
    cout << string(96, '-') << "\n";

    adrKategori K = L.first;
    int no = 1;
    bool ditemukan = false;

    while (K != Nil) {
        adrUnit U = K->firstUnit;
        while (U != Nil) {
            if (U->info.hargaPerHari >= hargaMin && U->info.hargaPerHari <= hargaMax) {
                ditemukan = true;
                cout << left
                     << setw(5)  << no++
                     << setw(15) << K->namaKategori
                     << setw(14) << U->info.platNomor
                     << setw(22) << U->info.merkNama
                     << setw(8)  << U->info.tahun
                     << "Rp" << setw(11) << U->info.hargaPerHari
                     << setw(10) << U->info.status << "\n";
            }
            U = U->nextUnit;
        }
        K = K->nextKategori;
    }

    if (!ditemukan) {
        cout << "Tidak ditemukan unit dalam rentang harga tersebut.\n";
    }
}

// Menghitung total seluruh unit kendaraan di semua kategori
// I.S. list L terdefinisi (bisa kosong atau berisi)
// F.S. mengembalikan jumlah seluruh unit kendaraan (0 jika kosong) tanpa mengubah L
int countTotalUnit(ListKategori L) {
    int total = 0;
    adrKategori K = L.first;
    while (K != Nil) {
        adrUnit U = K->firstUnit;
        while (U != Nil) {
            total++;
            U = U->nextUnit;
        }
        K = K->nextKategori;
    }
    return total;
}

// Menghitung jumlah unit kendaraan berdasarkan status tertentu
// I.S. list L dan string status terdefinisi
// F.S. mengembalikan jumlah unit dengan status yang sesuai tanpa mengubah L
int countUnitByStatus(ListKategori L, string status) {
    int total = 0;
    adrKategori K = L.first;
    while (K != Nil) {
        adrUnit U = K->firstUnit;
        while (U != Nil) {
            if (U->info.status == status) {
                total++;
            }
            U = U->nextUnit;
        }
        K = K->nextKategori;
    }
    return total;
}

// Mencari alamat node unit dengan harga sewa termurah dan termahal
// I.S. list L terdefinisi; unitTermurah dan unitTermahal sembarang
// F.S. unitTermurah dan unitTermahal menunjuk ke node harga min/max (Nil jika tidak ada unit) tanpa mengubah L
void getMinMaxHargaUnit(ListKategori L, adrUnit &unitTermurah, adrUnit &unitTermahal) {
    unitTermurah = Nil;
    unitTermahal = Nil;

    adrKategori K = L.first;
    while (K != Nil) {
        adrUnit U = K->firstUnit;
        while (U != Nil) {
            // inisialisasi dari unit pertama yang ditemukan agar aman jika kategori awal kosong
            if (unitTermurah == Nil || U->info.hargaPerHari < unitTermurah->info.hargaPerHari) {
                unitTermurah = U;
            }
            if (unitTermahal == Nil || U->info.hargaPerHari > unitTermahal->info.hargaPerHari) {
                unitTermahal = U;
            }
            U = U->nextUnit;
        }
        K = K->nextKategori;
    }
}

// Menghitung rata-rata harga sewa per hari dari seluruh unit kendaraan
// I.S. list L terdefinisi (bisa kosong atau berisi)
// F.S. mengembalikan rata-rata harga sewa seluruh unit (0.0 jika unit kosong) tanpa mengubah L
double getRataRataHargaSemua(ListKategori L) {
    long long totalHarga = 0;
    int totalUnit = 0;

    adrKategori K = L.first;
    while (K != Nil) {
        adrUnit U = K->firstUnit;
        while (U != Nil) {
            totalHarga += U->info.hargaPerHari;
            totalUnit++;
            U = U->nextUnit;
        }
        K = K->nextKategori;
    }

    // hindari pembagian dengan nol saat armada kosong
    if (totalUnit == 0) {
        return 0.0;
    }
    return static_cast<double>(totalHarga) / totalUnit;
}

// Menampilkan ringkasan jumlah total unit, tersedia, dan disewa untuk setiap kategori
// I.S. list L terdefinisi (bisa kosong atau berisi)
// F.S. tabel statistik per kategori tampil di layar (atau pesan jika belum ada kategori) tanpa mengubah L
void viewStatistikPerKategori(ListKategori L) {
    if (L.first == Nil) {
        cout << "Belum ada kategori yang terdaftar.\n";
        return;
    }

    cout << "\nStatistik Armada per Kategori:\n";
    cout << string(62, '-') << "\n";
    cout << left
         << setw(22) << "Kategori"
         << setw(14) << "Total Unit"
         << setw(14) << "Tersedia"
         << setw(12) << "Disewa" << "\n";
    cout << string(62, '-') << "\n";

    adrKategori K = L.first;
    while (K != Nil) {
        int total = 0;
        int tersedia = 0;
        int disewa = 0;

        adrUnit U = K->firstUnit;
        while (U != Nil) {
            total++;
            if (U->info.status == "Tersedia") {
                tersedia++;
            } else if (U->info.status == "Disewa") {
                disewa++;
            }
            U = U->nextUnit;
        }

        cout << left
             << setw(22) << K->namaKategori
             << setw(14) << total
             << setw(14) << tersedia
             << setw(12) << disewa << "\n";

        K = K->nextKategori;
    }
}