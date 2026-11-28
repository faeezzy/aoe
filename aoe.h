#ifndef AOE_H_INCLUDED
#define AOE_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/*
   REPLIKASI MEKANIK: PRODUCTION QUEUE + BUILDING HIERARCHY
   Game sumber : Age of Empires
   Struktur data:
     - Queue (linier)          -> antrean training unit tiap bangunan
     - Singly Linked List      -> daftar unit yang sudah selesai dilatih
     - Multi Linked List       -> list Building (parent) -> Queue + List Unit (child)
 */

//  Tipe bentukan
struct Unit {
    int idUnit;
    string namaUnit;
    int hp;
    int sisaWaktu;      // sisa tick training
    int food, wood;     // biaya (dipakai untuk refund)
};
struct ElmUnit;
typedef ElmUnit* adrUnit;
struct ElmUnit {
    Unit info;
    adrUnit next;
};

struct Queue {          // antrean training (FIFO)
    adrUnit head;
    adrUnit tail;
    int count;
};

struct Building {
    int idBuilding;
    string namaBuilding;
    int jenis;          // 0 Barracks, 1 Archery Range, 2 Stable
};
struct ElmBuilding;
typedef ElmBuilding* adrBuilding;
struct ElmBuilding {
    Building info;
    Queue antrean;          // child 1 : unit yang sedang antre
    adrUnit unitFirst;      // child 2 : unit yang sudah selesai (SLL)
    adrBuilding next;
};
struct ListBuilding {
    adrBuilding first;
    int nextIdBuilding;     // counter ID building (disimpan di list, bukan variabel global)
    int nextIdUnit;         // counter ID unit
};

struct Resource {
    int food, wood;
};

// ---------- Data katalog (aturan game, bukan struktur data yang dinilai) ----------
struct KatalogUnit {
    string nama; int hp; int food; int wood; int waktu; int jenisBuilding;
};
struct KatalogBuilding {
    string nama; int wood;
};
const int JML_UNIT = 4;
const int JML_BUILDING = 3;
const int MAX_ANTREAN = 5;

const KatalogUnit katalogUnit[JML_UNIT] = {
    {"Militia",  40, 50,  0, 3, 0},
    {"Spearman", 45, 35, 25, 3, 0},
    {"Archer",   30, 25, 45, 4, 1},
    {"Knight",  100, 60, 75, 6, 2}
};
const KatalogBuilding katalogBuilding[JML_BUILDING] = {
    {"Barracks", 175}, {"Archery Range", 175}, {"Stable", 175}
};

// Primitif Queue
void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
adrUnit createElmUnit(Unit u);
void enqueue(Queue &Q, adrUnit p);
void dequeue(Queue &Q, adrUnit &p);

//Primitif SLL unit selesai
void insertLastUnit(adrUnit &first, adrUnit p);

// Primitif Multi Linked List (Building)
void createListBuilding(ListBuilding &L);
adrBuilding createElmBuilding(Building b);
void insertLastBuilding(ListBuilding &L, adrBuilding p);
adrBuilding findBuilding(ListBuilding L, int id);

// Subprogram mekanik utama
void showAll(ListBuilding L);
void buildBuilding(ListBuilding &L, Resource &res, int pilihan);
void trainUnit(ListBuilding &L, Resource &res, int idBuilding, int pilihanUnit);
void processTick(ListBuilding L, int n);
void cancelSlot(ListBuilding L, Resource &res, int idBuilding, int slot);
void searchUnit(ListBuilding L, string nama);
void destroyBuilding(ListBuilding &L, int id);

#endif // AOE_H_INCLUDED
