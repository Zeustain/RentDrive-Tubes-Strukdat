#include <iostream>
#include "queue.h"

using namespace std;

void createQueueBooking(QueueBooking &Q)
{
    // I.S. Queue mungkin berisi antrean lama.
    // F.S. Queue diinisialisasi dalam keadaan kosong.
    Q.head = Nil;
    Q.tail = Nil;
}

bool isEmptyQueue(QueueBooking Q)
{
    // I.S. Queue tersedia.
    // F.S. Mengembalikan true jika Queue tidak memiliki elemen.
    return (Q.head == Nil);
}

adrAntrean alokasiAntrean(DataBooking data)
{
    // I.S. data booking tersedia.
    // F.S. Mengembalikan node antrean baru yang siap disambungkan.
    adrAntrean p = new ElmAntrean;
    p->info = data;
    p->next = Nil;
    return p;
}

void enqueueBooking(QueueBooking &Q, DataBooking data)
{
    // I.S. Queue mungkin kosong atau berisi antrean.
    // F.S. Data booking ditambahkan di bagian tail Queue.
    adrAntrean p = alokasiAntrean(data);

    if (isEmptyQueue(Q)) {
        Q.head = p;
    } else {
        Q.tail->next = p;
    }
    Q.tail = p;
}

bool dequeueBooking(QueueBooking &Q, DataBooking &dataKeluar)
{
    // I.S. Queue mungkin kosong atau berisi antrean.
    // F.S. Elemen head dihapus dan data keluar disimpan; head/tail ditautkan kembali.
    if (isEmptyQueue(Q)) {
        return false;
    }

    adrAntrean p = Q.head;
    dataKeluar = p->info;
    Q.head = p->next;

    if (Q.head == Nil) {
        Q.tail = Nil;
    }

    delete p;
    return true;
}

void viewQueueBooking(QueueBooking Q)
{
    // I.S. Queue mungkin kosong atau berisi antrean.
    // F.S. Kode booking ditampilkan dari head sampai tail atau pesan kosong ditampilkan.
    if (isEmptyQueue(Q)) {
        cout << "Antrean kosong." << endl;
        return;
    }else{
        adrAntrean p = Q.head;
        cout << "|kode booking|" << endl;
        while (p != Nil) {
            cout << p->info.kodeBooking << endl ;
            p = p->next;
        }
    }
}

int countAntrean(QueueBooking Q)
{
    // I.S. Queue tersedia.
    // F.S. Mengembalikan jumlah node booking dalam Queue.
    int count = 0;
    adrAntrean p = Q.head;

    while (p != Nil) {
        count++;
        p = p->next;
    }
 
    return count;
}