# TEAM BRIEF — TUGAS BESAR STRUKTUR DATA (RENTDRIVE)

**Proyek:** Sistem Informasi Penyewaan Kendaraan (**RentDrive**)  
**Repository GitHub:** `https://github.com/Zeustain/RentDrive-Tubes-Strukdat.git`  
**Bahasa:** C++ (Modular ADT: `include/*.h` dan `src/*.cpp`)  
**Target Rubrik Penilaian:** Script & Dokumentasi (40%), Kelengkapan Materi (30%), Output (15%), Presentasi (15%)

---

## 1. Pembagian Tugas & Kepemilikan File

Setiap anggota memiliki bobot kontribusi **25%** dan hanya bertanggung jawab mengedit file `.cpp` pada modulnya masing-masing.

| Anggota | Branch Git | File yang Dikerjakan | Fokus Modul |
| :--- | :--- | :--- | :--- |
| **Nehemia Pandu Indragiri** | `fitur-mll` | `src/mll.cpp` | Multi-Linked List (Armada & Kategori) |
| **Brilyant Keyza Hidayat** | `fitur-bst` | `src/bst.cpp` | Binary Search Tree (Database Member) |
| **Antony Dzaka Fadhilah** | `fitur-transaksi` | `src/queue.cpp`, `src/stack.cpp`, `src/transaksi.cpp` | Queue Booking, Stack Riwayat, & Orkestrasi Transaksi |
| **I Kadek Indra Mahottama** | `fitur-main-dummy` | `src/dummy.cpp`, `src/statistik.cpp`, `src/main.cpp` | Integrasi CLI, Dummy Data, Statistik Gabungan, & Deliverables |

---

## 2. Rincian Tugas yang HARUS Dilakukan per Anggota (DOs)

### Nehemia Pandu Indragiri — Modul MLL (`src/mll.cpp`)
* **Branch:** `fitur-mll`
* **Header Acuan:** `include/mll.h`
* **Daftar Fungsi yang Wajib Diimplementasikan (20 fungsi):**
  1. `createListKategori`, `alokasiKategori`, `alokasiUnit`
  2. `findKategori`, `findUnitByPlat`
  3. `insertKategori`, `insertUnit`
  4. `viewAllArmada`, `viewUnitByKategori`, `viewUnitTersedia`
  5. `updateHargaUnit`, `updateStatusUnit`
  6. `deleteUnit`, `deleteKategori`
  7. `searchUnitByRentangHarga`
  8. `countTotalUnit`, `countUnitByStatus`, `getMinMaxHargaUnit`, `getRataRataHargaSemua`, `viewStatistikPerKategori`
* **Aturan Logika & Edge Cases yang Harus Ditangani:**
  * `insertKategori`: Cek dulu dengan `findKategori`. Jika nama kategori sudah ada, return `false`.
  * `insertUnit`: Pastikan kategori tujuan ada **dan** `platNomor` belum pernah dipakai di kategori mana pun (`findUnitByPlat == Nil`). Jika salah satu gagal, return `false`.
  * **Standar String Status:** Gunakan teks persis `"Tersedia"` dan `"Disewa"` (perhatikan huruf kapital) agar sinkron dengan modul Transaksi dan Statistik.
  * `deleteUnit`: Tangani posisi unit di awal (`firstUnit`), tengah, maupun akhir, lalu lakukan `delete` pada node yang dihapus.
  * `deleteKategori`: Wajib mendealokasi (`delete`) **seluruh node unit (child)** di dalam kategori tersebut terlebih dahulu sebelum mendealokasi node kategorinya agar tidak terjadi *memory leak*.
  * `getMinMaxHargaUnit`: Jika list kosong atau belum ada unit, set `unitTermurah = Nil` dan `unitTermahal = Nil`.
  * `getRataRataHargaSemua`: Jika total unit `0`, langsung return `0.0` (hindari pembagian dengan nol).
* **Kontribusi Non-Kode:** Menyusun bagian penjelasan & *screenshot* fitur MLL untuk Laporan dan PPT.

---

### Brilyant Keyza Hidayat — Modul BST (`src/bst.cpp`)
* **Branch:** `fitur-bst`
* **Header Acuan:** `include/bst.h`
* **Daftar Fungsi yang Wajib Diimplementasikan (15 fungsi):**
  1. `createTreeMember`, `alokasiMember`
  2. `insertMember`, `findMember`
  3. `updateJumlahSewa`, `updateInfoMember`
  4. `deleteMember`
  5. `findMinIdMember`, `findMaxIdMember`
  6. `preOrderMember`, `inOrderMember`, `postOrderMember`, `levelOrderMember`
  7. `countTotalMember`, `findMemberTerloyal`
* **Aturan Logika & Edge Cases yang Harus Ditangani:**
  * `insertMember`: Pengurutan ketat berdasarkan `idMember` (`kiri < parent < kanan`). Jika `idMember` sudah ada, return `false`.
  * `updateJumlahSewa`: Cari node berdasarkan `idMember`. Tambahkan `delta` ke `jumlahSewa`, dan pastikan nilainya tidak pernah turun di bawah `0`.
  * `deleteMember`: Wajib menangani ketiga kasus penghapusan BST dengan benar disertai `delete` memori:
    1. Node *leaf* (0 anak).
    2. Node dengan 1 anak (kiri saja atau kanan saja).
    3. Node dengan 2 anak (ganti dengan *inorder successor* menggunakan `findMinIdMember(root->right)` lalu hapus node successor tersebut).
  * `levelOrderMember`: Gunakan antrean lokal di dalam `src/bst.cpp` (misalnya array pointer sederhana atau `#include <queue>` standar C++) agar `bst.cpp` tidak bergantung pada `include/queue.h`.
  * `findMemberTerloyal`: Karena BST diurutkan berdasarkan `idMember` (bukan `jumlahSewa`), fungsi ini **harus menelusuri seluruh node tree** secara rekursif untuk mencari `jumlahSewa` tertinggi.
* **Kontribusi Non-Kode:** Menyusun bagian penjelasan & *screenshot* BST (termasuk 4 hasil traversal dan 3 kasus delete) untuk Laporan dan PPT.

---

### Antony Dzaka Fadhilah — Modul Queue, Stack, & Transaksi (`src/queue.cpp`, `src/stack.cpp`, `src/transaksi.cpp`)
* **Branch:** `fitur-transaksi`
* **Header Acuan:** `include/queue.h`, `include/stack.h`, `include/transaksi.h`
* **Daftar Fungsi yang Wajib Diimplementasikan:**
  * **`src/queue.cpp` (7 fungsi):** `createQueueBooking`, `isEmptyQueue`, `alokasiAntrean`, `enqueueBooking`, `dequeueBooking`, `viewQueueBooking`, `countAntrean`.
  * **`src/stack.cpp` (9 fungsi):** `createStackRiwayat`, `isEmptyStack`, `isFullStack`, `pushRiwayat`, `popRiwayat`, `peekRiwayat`, `viewStackRiwayat`, `countTotalTransaksi`, `sumTotalPendapatan`.
  * **`src/transaksi.cpp` (4 fungsi):** `daftarBooking`, `prosesAntreanTerdepan`, `kembalikanKendaraan`, `undoTransaksiTerakhir`.
* **Aturan Logika & Edge Cases yang Harus Ditangani:**
  * `dequeueBooking`: Pastikan saat node terakhir diambil, `Q.head` dan `Q.tail` sama-sama di-set ke `Nil`, lalu lakukan `delete` pada node yang dikeluarkan.
  * `daftarBooking`:
    1. Validasi `idMember` lewat `findMember(root, idMember)`. Jika `Nil`, gagalkan booking.
    2. Validasi `platPilihan` lewat `findUnitByPlat(L, platPilihan)`. Jika `Nil` atau statusnya bukan `"Tersedia"`, gagalkan booking.
    3. Validasi `lamaSewa > 0`.
    4. Ambil `namaPenyewa` langsung dari node member yang ditemukan, lalu panggil `enqueueBooking`.
  * `prosesAntreanTerdepan`:
    1. Jika `isEmptyQueue(Q)` atau `isFullStack(S)`, return `false`.
    2. Ambil pesanan terdepan via `dequeueBooking`.
    3. **Validasi ulang bentrok plat:** Cek lagi `findUnitByPlat` dan pastikan status unit masih `"Tersedia"` (mencegah sewa ganda jika dua antrean memilih plat yang sama). Jika sudah `"Disewa"`, tampilkan pesan gagal dan return `false`.
    4. Ubah status unit menjadi `"Disewa"` (`updateStatusUnit`), tambah `jumlahSewa` member sebesar `+1` (`updateJumlahSewa`), hitung `totalBiaya = lamaSewa * unit->info.hargaPerHari`, lalu simpan ke Stack via `pushRiwayat` (pastikan `idMember` ikut tersimpan di `LogTransaksi`).
  * `kembalikanKendaraan`: Cek unit via `findUnitByPlat`. Hanya ubah status ke `"Tersedia"` jika unit ada dan status saat ini `"Disewa"`.
  * `undoTransaksiTerakhir`:
    1. Lakukan `popRiwayat`. Jika Stack kosong, return `false`.
    2. Kembalikan status unit (`logKeluar.platNomor`) menjadi `"Tersedia"`.
    3. Kurangi `jumlahSewa` member (`logKeluar.idMember`) sebesar `-1`.
* **Kontribusi Non-Kode:** Menyusun bagian penjelasan & *screenshot* alur Queue, Stack, Proses Sewa, dan Undo untuk Laporan dan PPT.

---

### I Kadek Indra Mahottama — Integrasi, Dummy, Statistik, & Main (`src/dummy.cpp`, `src/statistik.cpp`, `src/main.cpp`)
* **Branch:** `fitur-main-dummy`
* **Header Acuan:** `include/dummy.h`, `include/statistik.h`, seluruh header untuk `main.cpp`
* **Daftar Tugas yang Wajib Diimplementasikan:**
  * **`src/dummy.cpp` (`initDummyData`):** Mengisi data awal yang **saling sinkron** antar 4 struktur data:
    * **MLL:** 3 kategori (`Mobil MPV`, `Mobil SUV`, `Motor Matic`) dan 7 unit (`R 1001 AA`, `R 1002 AB` [Disewa], `R 1003 AC`, `R 2001 BA`, `R 2002 BB` [Disewa], `R 3001 CA`, `R 3002 CB`).
    * **BST:** 7 member dimasukkan berurutan `104, 102, 106, 101, 103, 105, 107` agar tree seimbang.
    * **Stack:** 2 log transaksi awal (`BK001` oleh ID `102` untuk `R 1002 AB`, dan `BK002` oleh ID `106` untuk `R 2002 BB`) agar sinkron dengan unit berstatus `"Disewa"`.
    * **Queue:** 2 antrean menunggu (`BK003` oleh ID `103` untuk `R 1001 AA`, dan `BK004` oleh ID `105` untuk `R 3002 CB`).
  * **`src/statistik.cpp` (`tampilkanLaporanStatistik`):** Memanggil seluruh fungsi helper dari MLL, BST, Queue, dan Stack untuk menampilkan: total unit, jumlah tersedia vs disewa, statistik per kategori, unit termurah & termahal, rata-rata harga sewa, total member, ID terkecil & terbesar, member terloyal, jumlah antrean aktif, total transaksi, dan total estimasi pendapatan.
  * **`src/main.cpp`:** Membangun menu CLI 6 kategori utama (`[1]` Armada, `[2]` Member, `[3]` Antrean & Sewa, `[4]` Riwayat & Undo, `[5]` Pencarian, `[6]` Laporan & Statistik, `[0]` Keluar) beserta submenu-nya. Tangani input string berspasi (plat nomor, nama, kategori) dengan `cin.ignore()` + `getline(cin, ...)` agar input tidak lompat.
* **Kontribusi Non-Kode:** Mengoordinasi penggabungan PR di GitHub, pembuatan Flowchart Sistem, kompilasi Laporan akhir (Bab 1–6), penyusunan PPT, dan editing Video Demo.

---

## 3. Aturan Ketat: Apa yang JANGAN Dilakukan (DON'Ts)

### A. Larangan di Git & GitHub
1. **JANGAN pernah melakukan `git push` langsung ke branch `main`.** Semua pengerjaan wajib di branch masing-masing lalu digabungkan lewat *Pull Request* (PR).
2. **JANGAN mengedit file `.cpp` milik anggota lain** tanpa izin dan koordinasi di grup (sumber utama *merge conflict*).
3. **JANGAN mengunggah file hasil kompilasi** (`.exe`, `.o`, `.out`) atau folder konfigurasi lokal (`.vscode/`) ke GitHub. Pastikan `.gitignore` tidak dihapus atau diubah sembarangan.
4. **JANGAN melakukan `git push --force`** pada branch yang sudah dipakai bersama.

### B. Larangan pada Kode & Arsitektur Program
1. **JANGAN mengubah apa pun di folder `include/*.h`** (nama struct, nama atribut, tipe data, nama fungsi, maupun urutan parameter) secara sepihak. Jika memang terpaksa diubah, wajib diskusikan di grup dan perbarui lewat branch `main` bersama-sama.
2. **JANGAN mendefinisikan ulang nama generik** seperti `typedef ... address;` atau `typedef ... infotype;` di level global agar tidak memicu error *conflicting declaration* saat semua file digabungkan.
3. **JANGAN membuat fungsi `int main()` tambahan** di dalam file modul (`mll.cpp`, `bst.cpp`, `queue.cpp`, `stack.cpp`, `transaksi.cpp`, `statistik.cpp`, `dummy.cpp`). Jika ingin membuat file uji coba lokal sementara (misal `test_mll.cpp`), **jangan ikut di-`git add` / di-`commit`** ke GitHub.
4. **JANGAN membiarkan *memory leak*** pada operasi hapus (`deleteUnit`, `deleteKategori`, `deleteMember`, `dequeueBooking`). Setiap node hasil `new` yang dilepas dari struktur wajib di-`delete`.
5. **JANGAN menuliskan variasi huruf besar/kecil yang berbeda** untuk status kendaraan. Wajib persis `"Tersedia"` dan `"Disewa"`.
6. **JANGAN membiarkan file `.cpp` tanpa dokumentasi komentar.** Karena bobot rubrik **Script & Dokumentasi adalah 40%**, lengkapi setiap implementasi fungsi di file `.cpp` dengan komentar singkat (`I.S.`, `F.S.`, dan penjelasan logika penting).
7. **JANGAN mencampur `cin >>` dan `getline()` tanpa membersihkan buffer** (`cin.ignore(...)`), terutama di `main.cpp`, karena akan menyebabkan input plat nomor atau nama terlewati saat demo.

---

## 4. Alur Kerja GitHub & Checklist Sebelum Pull Request

### Langkah Awal (Dilakukan Sekali oleh Tiap Anggota)
```bash
git clone [https://github.com/Zeustain/RentDrive-Tubes-Strukdat.git](https://github.com/Zeustain/RentDrive-Tubes-Strukdat.git)
cd RentDrive-Tubes-Strukdat
git checkout -b <nama-branch-kamu>
```

### Langkah Rutin Saat Selesai Mengerjakan Fitur
```bash
# 1. Tarik update terbaru dari main terlebih dahulu
git pull origin main

# 2. Pastikan kode bebas error syntax sebelum commit
# (Saat semua modul sudah siap, uji dengan perintah compile penuh berikut)
g++ -Iinclude src/main.cpp src/mll.cpp src/bst.cpp src/queue.cpp src/stack.cpp src/transaksi.cpp src/statistik.cpp src/dummy.cpp -o rentdrive

# 3. Simpan dan kirim ke branch masing-masing
git status
git add src/<file-tanggung-jawab-kamu>.cpp
git commit -m "feat(<modul>): deskripsi singkat fitur yang diselesaikan"
git push -u origin <nama-branch-kamu>
```

### Urutan Merge Pull Request yang Disarankan
1. Merge `fitur-mll` (Anggota 1) dan `fitur-bst` (Anggota 2) terlebih dahulu ke `main`.
2. Anggota 3 dan Anggota 4 menjalankan `git pull origin main` di branch lokalnya untuk mendapat kode MLL & BST yang sudah jadi.
3. Merge `fitur-transaksi` (Anggota 3) ke `main`.
4. Merge `fitur-main-dummy` (Anggota 4) ke `main`, lalu lakukan pengujian menyeluruh bersama-sama sebelum perekaman video demo.
````[cite: 45, 46, 47]

---

Satu catatan kecil sebelum kamu *push* dokumen brief di atas: apabila kamu memilih tetap menghapus komentar di `.h` agar tampil bersih, pastikan seluruh anggota tetap menuliskan komentar dokumentasi (`I.S.`, `F.S.`, dan penjelasan logika) secara lengkap di masing-masing file `.cpp` karena komponen **Script dan Dokumentasi** memiliki bobot 40% pada panduan penilaian[cite: 47].

Apakah kamu ingin saya buatkan juga draf implementasi awal untuk modul yang menjadi bagianmu (misalnya `src/dummy.cpp`, `src/statistik.cpp`, dan `src/main.cpp` atau salah satu modul lainnya)?