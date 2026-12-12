#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "mll.h"
#include "bst.h"
#include "queue.h"
#include "stack.h"

bool daftarBooking(ListKategori L, adrMember root, QueueBooking &Q,
                   string kodeBooking, int idMember, string platPilihan, int lamaSewa);
bool prosesAntreanTerdepan(ListKategori &L, adrMember root,
                           QueueBooking &Q, StackRiwayat &S);
bool kembalikanKendaraan(ListKategori &L, string platNomor);
bool undoTransaksiTerakhir(ListKategori &L, adrMember root, StackRiwayat &S);

#endif