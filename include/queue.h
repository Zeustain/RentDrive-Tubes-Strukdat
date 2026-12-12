#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>

#ifndef Nil
#define Nil NULL
#endif

using namespace std;

struct DataBooking {
    string kodeBooking;
    int idMember;
    string namaPenyewa;
    string platPilihan;
    int lamaSewa;
};

typedef struct ElmAntrean *adrAntrean;

struct ElmAntrean {
    DataBooking info;
    adrAntrean next;
};

struct QueueBooking {
    adrAntrean head;
    adrAntrean tail;
};

void createQueueBooking(QueueBooking &Q);
bool isEmptyQueue(QueueBooking Q);
adrAntrean alokasiAntrean(DataBooking data);
void enqueueBooking(QueueBooking &Q, DataBooking data);
bool dequeueBooking(QueueBooking &Q, DataBooking &dataKeluar);
void viewQueueBooking(QueueBooking Q);
int countAntrean(QueueBooking Q);

#endif