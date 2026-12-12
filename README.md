# RentDrive - Sistem Informasi Penyewaan Kendaraan

Tugas Besar Mata Kuliah **Algoritma dan Struktur Data** menggunakan bahasa **C++**.  
Aplikasi berbasis konsol (CLI) ini dirancang untuk mengelola armada kendaraan, data pelanggan (*member*), antrean pemesanan, riwayat transaksi (termasuk fitur *Undo*), serta laporan statistik operasional rental.

## Struktur Data yang Digunakan
1. **Multi-Linked List (MLL — 1 ke N):** Mengelola Kategori Kendaraan (*Parent*) dan Unit Kendaraan (*Child*).
2. **Binary Search Tree (BST):** Mengelola Database Member terurut berdasarkan `idMember` beserta traversal (*Preorder, Inorder, Postorder, Level Order*).
3. **Queue (FIFO — Linked List):** Mengelola Antrean Pemesanan (*Booking*) pelanggan.
4. **Stack (LIFO — Array):** Menyimpan Log Riwayat Transaksi dan mendukung fitur *Undo* transaksi terakhir.

## Struktur Folder Proyek
```text
RentDrive-Tubes-Strukdat/
├── .gitignore
├── README.md
├── include/           # Kontrak file header (.h) — dikunci bersama
│   ├── mll.h
│   ├── bst.h
│   ├── queue.h
│   ├── stack.h
│   ├── transaksi.h
│   ├── statistik.h
│   └── dummy.h
├── src/               # File implementasi (.cpp) per anggota
│   ├── mll.cpp
│   ├── bst.cpp
│   ├── queue.cpp
│   ├── stack.cpp
│   ├── transaksi.cpp
│   ├── statistik.cpp
│   ├── dummy.cpp
│   └── main.cpp
└── docs/              # Flowchart, screenshot output, dan laporan
```

## Pembagian Modul & Branch
| Anggota | Branch | File Tanggung Jawab | Fokus Pekerjaan |
| :--- | :--- | :--- | :--- |
| Anggota 1 | `fitur-mll` | `src/mll.cpp` | CRUD Kategori & Unit, Search Plat/Harga, helper statistik armada |
| Anggota 2 | `fitur-bst` | `src/bst.cpp` | CRUD Member (termasuk Delete 3 kasus), 4 Traversal, Most-Left/Right, Member Terloyal |
| Anggota 3 | `fitur-transaksi` | `src/queue.cpp`, `src/stack.cpp`, `src/transaksi.cpp` | Queue Booking, Stack Riwayat, Proses Sewa, Pengembalian, dan Undo |
| Anggota 4 | `fitur-main-dummy` | `src/dummy.cpp`, `src/statistik.cpp`, `src/main.cpp` | Data dummy sinkron, laporan statistik gabungan, menu CLI, integrasi & dokumentasi |

## Cara Compile & Menjalankan Program
Jalankan perintah berikut dari *root* folder proyek (`RentDrive-Tubes-Strukdat/`):

**Kompilasi:**
```bash
g++ -Iinclude src/main.cpp src/mll.cpp src/bst.cpp src/queue.cpp src/stack.cpp src/transaksi.cpp src/statistik.cpp src/dummy.cpp -o rentdrive
```

**Menjalankan Program:**
* Windows (PowerShell/CMD):
  ```powershell
  .\rentdrive.exe
  ```
* Linux / macOS / Git Bash:
  ```bash
  ./rentdrive
  ```

## Aturan Kerja Tim (GitHub Workflow)
1. **Jangan melakukan `push` langsung ke branch `main`.** Selalu kerjakan kode pada branch masing-masing.
2. **Jangan mengubah nama struct, tipe data, atau prototipe fungsi di folder `include/`** tanpa kesepakatan bersama di grup agar tidak menimbulkan konflik kompilasi.
3. Lengkapi setiap fungsi/prosedur di file `.cpp` dengan komentar dokumentasi (`I.S.`, `F.S.`, dan penjelasan singkat).
4. Sebelum melakukan `push` atau membuka *Pull Request* ke `main`, jalankan `git pull origin main` terlebih dahulu untuk memastikan kode lokal tetap sinkron.