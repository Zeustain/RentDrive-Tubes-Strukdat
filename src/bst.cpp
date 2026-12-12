#include "bst.h"
#include <queue>

// Mencetak satu data member ke layar
static void printDataMember(const DataMember &m) {
    cout << "ID: " << m.idMember
         << " | Nama: " << m.nama
         << " | Telp: " << m.noTelp
         << " | Jumlah Sewa: " << m.jumlahSewa << endl;
}

// Membuat tree member kosong
void createTreeMember(adrMember &root) {
    root = Nil;
}

// Membuat node member baru di memori dan mengembalikan alamatnya
adrMember alokasiMember(DataMember data) {
    adrMember P = new NodeMember;
    P->info = data;
    P->left = Nil;
    P->right = Nil;
    return P;
}

// Menambahkan member baru ke BST sesuai aturan (kiri < parent < kanan), gagal jika ID duplikat
bool insertMember(adrMember &root, DataMember data) {
    if (root == Nil) {
        root = alokasiMember(data);
        return true;
    }

    if (data.idMember < root->info.idMember) {
        return insertMember(root->left, data);
    } else if (data.idMember > root->info.idMember) {
        return insertMember(root->right, data);
    } else {
        return false; // ID sudah ada
    }
}

// Mencari member berdasarkan ID dan mengembalikan alamat nodenya (Nil jika tidak ketemu)
adrMember findMember(adrMember root, int idMember) {
    if (root == Nil || root->info.idMember == idMember) {
        return root;
    }

    if (idMember < root->info.idMember) {
        return findMember(root->left, idMember);
    } else {
        return findMember(root->right, idMember);
    }
}

// Mengubah jumlah sewa member (tambah/kurang) dan menjaga agar nilainya minimal 0
bool updateJumlahSewa(adrMember root, int idMember, int delta) {
    adrMember target = findMember(root, idMember);
    if (target == Nil) {
        return false;
    }

    target->info.jumlahSewa += delta;
    if (target->info.jumlahSewa < 0) {
        target->info.jumlahSewa = 0;
    }
    return true;
}

// Memperbarui nama dan nomor telepon member berdasarkan ID
bool updateInfoMember(adrMember root, int idMember, string namaBaru, string noTelpBaru) {
    adrMember target = findMember(root, idMember);
    if (target == Nil) {
        return false;
    }

    target->info.nama = namaBaru;
    target->info.noTelp = noTelpBaru;
    return true;
}

// Menghapus member berdasarkan ID dengan menangani 3 kasus BST (leaf, 1 anak, 2 anak)
bool deleteMember(adrMember &root, int idMember) {
    if (root == Nil) {
        return false;
    }

    if (idMember < root->info.idMember) {
        return deleteMember(root->left, idMember);
    } else if (idMember > root->info.idMember) {
        return deleteMember(root->right, idMember);
    } else {
        // Kasus 1: Node tidak punya anak (leaf)
        if (root->left == Nil && root->right == Nil) {
            delete root;
            root = Nil;
        }
        // Kasus 2a: Node hanya punya anak kanan
        else if (root->left == Nil) {
            adrMember temp = root;
            root = root->right;
            delete temp;
        }
        // Kasus 2b: Node hanya punya anak kiri
        else if (root->right == Nil) {
            adrMember temp = root;
            root = root->left;
            delete temp;
        }
        // Kasus 3: Node punya 2 anak, ganti dengan ID terkecil di subtree kanan
        else {
            adrMember successor = findMinIdMember(root->right);
            root->info = successor->info;
            deleteMember(root->right, successor->info.idMember);
        }
        return true;
    }
}

// Mengembalikan alamat node dengan ID member terkecil (paling kiri)
adrMember findMinIdMember(adrMember root) {
    if (root == Nil) {
        return Nil;
    }
    adrMember curr = root;
    while (curr->left != Nil) {
        curr = curr->left;
    }
    return curr;
}

// Mengembalikan alamat node dengan ID member terbesar (paling kanan)
adrMember findMaxIdMember(adrMember root) {
    if (root == Nil) {
        return Nil;
    }
    adrMember curr = root;
    while (curr->right != Nil) {
        curr = curr->right;
    }
    return curr;
}

// Menampilkan seluruh member dengan urutan Pre-Order (Root -> Left -> Right)
void preOrderMember(adrMember root) {
    if (root != Nil) {
        printDataMember(root->info);
        preOrderMember(root->left);
        preOrderMember(root->right);
    }
}

// Menampilkan seluruh member dengan urutan In-Order (Left -> Root -> Right / terurut menaik)
void inOrderMember(adrMember root) {
    if (root != Nil) {
        inOrderMember(root->left);
        printDataMember(root->info);
        inOrderMember(root->right);
    }
}

// Menampilkan seluruh member dengan urutan Post-Order (Left -> Right -> Root)
void postOrderMember(adrMember root) {
    if (root != Nil) {
        postOrderMember(root->left);
        postOrderMember(root->right);
        printDataMember(root->info);
    }
}

// Menampilkan seluruh member secara Level-Order (per tingkat dari atas ke bawah)
void levelOrderMember(adrMember root) {
    if (root == Nil) {
        return;
    }

    queue<adrMember> q;
    q.push(root);

    while (!q.empty()) {
        adrMember curr = q.front();
        q.pop();

        printDataMember(curr->info);

        if (curr->left != Nil) {
            q.push(curr->left);
        }
        if (curr->right != Nil) {
            q.push(curr->right);
        }
    }
}

// Menghitung dan mengembalikan total seluruh member di dalam BST
int countTotalMember(adrMember root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + countTotalMember(root->left) + countTotalMember(root->right);
}

// Mencari dan mengembalikan alamat member dengan jumlah sewa terbanyak
adrMember findMemberTerloyal(adrMember root) {
    if (root == Nil) {
        return Nil;
    }

    adrMember terloyal = root;
    adrMember kiri = findMemberTerloyal(root->left);
    adrMember kanan = findMemberTerloyal(root->right);

    if (kiri != Nil && kiri->info.jumlahSewa > terloyal->info.jumlahSewa) {
        terloyal = kiri;
    }
    if (kanan != Nil && kanan->info.jumlahSewa > terloyal->info.jumlahSewa) {
        terloyal = kanan;
    }

    return terloyal;
}