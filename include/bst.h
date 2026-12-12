#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>

#ifndef Nil
#define Nil NULL
#endif

using namespace std;

struct DataMember {
    int idMember;
    string nama;
    string noTelp;
    int jumlahSewa;
};

typedef struct NodeMember *adrMember;

struct NodeMember {
    DataMember info;
    adrMember left;
    adrMember right;
};

void createTreeMember(adrMember &root);
adrMember alokasiMember(DataMember data);
bool insertMember(adrMember &root, DataMember data);
adrMember findMember(adrMember root, int idMember);
bool updateJumlahSewa(adrMember root, int idMember, int delta);
bool updateInfoMember(adrMember root, int idMember, string namaBaru, string noTelpBaru);
bool deleteMember(adrMember &root, int idMember);
adrMember findMinIdMember(adrMember root);
adrMember findMaxIdMember(adrMember root);
void preOrderMember(adrMember root);
void inOrderMember(adrMember root);
void postOrderMember(adrMember root);
void levelOrderMember(adrMember root);
int countTotalMember(adrMember root);
adrMember findMemberTerloyal(adrMember root);

#endif