#include <iostream>
#include <include/queue.h>

using namespace std;

void createQueueBooking(QueueBooking &Q)
{
    Q.head = Nil;
    Q.tail = Nil;
}

bool isEmptyQueue(QueueBooking Q)
{
    return (Q.head == Nil);
}

adrAntrean alokasiAntrean(DataBooking data)
{
    adrAntrean p = new ElmAntrean;
    p->info = data;
    p->next = Nil;
    return p;
}

void enqueueBooking(QueueBooking &Q, DataBooking data)
{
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
    int count = 0;
    adrAntrean p = Q.head;

    while (p != Nil) {
        count++;
        p = p->next;
    }
 
    return count;
}