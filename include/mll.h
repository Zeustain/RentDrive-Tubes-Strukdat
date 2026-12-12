#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

#ifndef Nil
#define Nil NULL
#endif

using namespace std;

struct DataUnit {
    string platNomor;
    string merkNama;
    int tahun;
    int hargaPerHari;
    string status;
};

typedef struct ElmUnit *adrUnit;
typedef struct ElmKategori *adrKategori;

struct ElmUnit {
    DataUnit info;
    adrUnit nextUnit;
};

struct ElmKategori {
    string namaKategori;
    adrKategori nextKategori;
    adrUnit firstUnit;
};

struct ListKategori {
    adrKategori first;
};

void createListKategori(ListKategori &L);
adrKategori alokasiKategori(string namaKategori);
adrUnit alokasiUnit(DataUnit data);
adrKategori findKategori(ListKategori L, string namaKategori);
adrUnit findUnitByPlat(ListKategori L, string platNomor);
bool insertKategori(ListKategori &L, string namaKategori);
bool insertUnit(ListKategori &L, string namaKategori, DataUnit data);
void viewAllArmada(ListKategori L);
void viewUnitByKategori(ListKategori L, string namaKategori);
void viewUnitTersedia(ListKategori L);
bool updateHargaUnit(ListKategori &L, string platNomor, int hargaBaru);
bool updateStatusUnit(ListKategori &L, string platNomor, string statusBaru);
bool deleteUnit(ListKategori &L, string platNomor);
bool deleteKategori(ListKategori &L, string namaKategori);
void searchUnitByRentangHarga(ListKategori L, int hargaMin, int hargaMax);
int countTotalUnit(ListKategori L);
int countUnitByStatus(ListKategori L, string status);
void getMinMaxHargaUnit(ListKategori L, adrUnit &unitTermurah, adrUnit &unitTermahal);
double getRataRataHargaSemua(ListKategori L);
void viewStatistikPerKategori(ListKategori L);

#endif