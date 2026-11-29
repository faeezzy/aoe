#include "aoe.h"


// PRIMITIF QUEUE
void createQueue(Queue &Q) { Q.head = NULL; Q.tail = NULL; Q.count = 0; }
bool isEmptyQueue(Queue Q) { return Q.head == NULL; }

adrUnit createElmUnit(Unit u) {
    adrUnit p = new ElmUnit;
    p->info = u;
    p->next = NULL;
    return p;
}

void enqueue(Queue &Q, adrUnit p) {
    if (isEmptyQueue(Q)) { Q.head = p; Q.tail = p; }
    else { Q.tail->next = p; Q.tail = p; }
    Q.count++;
}

void dequeue(Queue &Q, adrUnit &p) {
    p = NULL;
    if (isEmptyQueue(Q)) return;
    p = Q.head;
    Q.head = p->next;
    if (Q.head == NULL) Q.tail = NULL;
    p->next = NULL;
    Q.count--;
}

// PRIMITIF SLL UNIT SELESAI
void insertLastUnit(adrUnit &first, adrUnit p) {
    if (first == NULL) first = p;
    else {
        adrUnit q = first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}


// PRIMITIF MULTI LINKED LIST (BUILDING)

void createListBuilding(ListBuilding &L) {
    L.first = NULL;
    L.nextIdBuilding = 1;
    L.nextIdUnit = 1;
}

adrBuilding createElmBuilding(Building b) {
    adrBuilding p = new ElmBuilding;
    p->info = b;
    createQueue(p->antrean);
    p->unitFirst = NULL;
    p->next = NULL;
    return p;
}

void insertLastBuilding(ListBuilding &L, adrBuilding p) {
    if (L.first == NULL) L.first = p;
    else {
        adrBuilding q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

adrBuilding findBuilding(ListBuilding L, int id) {
    adrBuilding p = L.first;
    while (p != NULL && p->info.idBuilding != id) p = p->next;
    return p;
}


// SUBPROGRAM MEKANIK UTAMA


// Tampilkan semua building + antrean + unit selesai (traversal multi list)
void showAll(ListBuilding L) {
    if (L.first == NULL) { cout << "Belum ada bangunan.\n"; return; }
    for (adrBuilding b = L.first; b != NULL; b = b->next) {
        cout << "\n[" << b->info.idBuilding << "] " << b->info.namaBuilding
             << "  (antrean " << b->antrean.count << "/" << MAX_ANTREAN << ")\n";
        cout << "  Antrean : ";
        if (isEmptyQueue(b->antrean)) cout << "-";
        int slot = 1;
        for (adrUnit u = b->antrean.head; u != NULL; u = u->next, slot++) {
            cout << "(" << slot << ")" << u->info.namaUnit
                 << (slot == 1 ? "*" : "") << "[" << u->info.sisaWaktu << "t] ";
        }
        cout << "\n  Selesai : ";
        if (b->unitFirst == NULL) cout << "-";
        for (adrUnit u = b->unitFirst; u != NULL; u = u->next)
            cout << "#" << u->info.idUnit << " " << u->info.namaUnit
                 << "(HP " << u->info.hp << ") ";
        cout << "\n";
    }
    cout << "\n(* = sedang dilatih)\n";
}

// Bangun building baru
void buildBuilding(ListBuilding &L, Resource &res, int pilihan) {
    if (pilihan < 0 || pilihan >= JML_BUILDING) { cout << "Pilihan tidak valid.\n"; return; }
    if (res.wood < katalogBuilding[pilihan].wood) { cout << "Wood tidak cukup.\n"; return; }
    res.wood -= katalogBuilding[pilihan].wood;
    Building b = { L.nextIdBuilding++, katalogBuilding[pilihan].nama, pilihan };
    insertLastBuilding(L, createElmBuilding(b));
    cout << katalogBuilding[pilihan].nama << " berhasil dibangun (ID " << b.idBuilding << ").\n";
}

// Latih unit -> masuk antrean building
void trainUnit(ListBuilding &L, Resource &res, int idBuilding, int pilihanUnit) {
    adrBuilding b = findBuilding(L, idBuilding);
    if (b == NULL) { cout << "Building tidak ditemukan.\n"; return; }
    if (pilihanUnit < 0 || pilihanUnit >= JML_UNIT) { cout << "Unit tidak valid.\n"; return; }
    KatalogUnit k = katalogUnit[pilihanUnit];
    if (k.jenisBuilding != b->info.jenis) { cout << b->info.namaBuilding << " tidak bisa melatih " << k.nama << ".\n"; return; }
    if (b->antrean.count >= MAX_ANTREAN) { cout << "Antrean penuh.\n"; return; }
    if (res.food < k.food || res.wood < k.wood) { cout << "Resource tidak cukup.\n"; return; }
    res.food -= k.food; res.wood -= k.wood;
    Unit u = { L.nextIdUnit++, k.nama, k.hp, k.waktu, k.food, k.wood };
    enqueue(b->antrean, createElmUnit(u));
    cout << k.nama << " masuk antrean " << b->info.namaBuilding << " (slot " << b->antrean.count << ").\n";
}

// Maju n tick: unit terdepan tiap building berkurang waktunya, kalau 0 -> dequeue -> masuk list selesai
void processTick(ListBuilding L, int n) {
    for (int t = 1; t <= n; t++) {
        cout << "-- Tick " << t << " --\n";
        for (adrBuilding b = L.first; b != NULL; b = b->next) {
            if (!isEmptyQueue(b->antrean)) {
                b->antrean.head->info.sisaWaktu--;
                if (b->antrean.head->info.sisaWaktu <= 0) {
                    adrUnit done;
                    dequeue(b->antrean, done);
                    insertLastUnit(b->unitFirst, done);
                    cout << done->info.namaUnit << " #" << done->info.idUnit
                         << " selesai dilatih di " << b->info.namaBuilding << ".\n";
                }
            }
        }
    }
}

// Batalkan unit di slot tertentu pada antrean, resource dikembalikan
void cancelSlot(ListBuilding L, Resource &res, int idBuilding, int slot) {
    adrBuilding b = findBuilding(L, idBuilding);
    if (b == NULL) { cout << "Building tidak ditemukan.\n"; return; }
    if (slot < 1 || slot > b->antrean.count) { cout << "Slot tidak valid.\n"; return; }
    adrUnit target = NULL;
    if (slot == 1) {
        dequeue(b->antrean, target);
    } else {
        adrUnit prev = b->antrean.head;
        for (int i = 1; i < slot - 1; i++) prev = prev->next;
        target = prev->next;
        prev->next = target->next;
        if (target == b->antrean.tail) b->antrean.tail = prev;
        target->next = NULL;
        b->antrean.count--;
    }
    res.food += target->info.food;
    res.wood += target->info.wood;
    cout << target->info.namaUnit << " dibatalkan, resource dikembalikan.\n";
    delete target;
}

// Ubah huruf besar menjadi kecil tanpa fungsi pustaka (agar pencarian tidak peka huruf besar/kecil)
string keHurufKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + ('a' - 'A');
    }
    return s;
}

// Cari unit (antrean + selesai) di seluruh building berdasarkan nama (tidak peka huruf besar/kecil)
void searchUnit(ListBuilding L, string nama) {
    bool ketemu = false;
    string kunci = keHurufKecil(nama);
    for (adrBuilding b = L.first; b != NULL; b = b->next) {
        int slot = 1;
        for (adrUnit u = b->antrean.head; u != NULL; u = u->next, slot++)
            if (keHurufKecil(u->info.namaUnit) == kunci) {
                cout << u->info.namaUnit << " #" << u->info.idUnit << " di antrean " << b->info.namaBuilding << " slot " << slot << ".\n";
                ketemu = true;
            }
        for (adrUnit u = b->unitFirst; u != NULL; u = u->next)
            if (keHurufKecil(u->info.namaUnit) == kunci) {
                cout << u->info.namaUnit << " #" << u->info.idUnit << " sudah selesai di " << b->info.namaBuilding << ".\n";
                ketemu = true;
            }
    }
    if (!ketemu) cout << "Unit " << nama << " tidak ditemukan.\n";
}

// Hancurkan building beserta seluruh child-nya
void destroyBuilding(ListBuilding &L, int id) {
    adrBuilding prev = NULL, b = L.first;
    while (b != NULL && b->info.idBuilding != id) { prev = b; b = b->next; }
    if (b == NULL) { cout << "Building tidak ditemukan.\n"; return; }
    if (prev == NULL) L.first = b->next; else prev->next = b->next;
    adrUnit u;
    int hapus = 0;
    while (!isEmptyQueue(b->antrean)) { dequeue(b->antrean, u); delete u; hapus++; }
    while (b->unitFirst != NULL) { u = b->unitFirst; b->unitFirst = u->next; delete u; hapus++; }
    cout << b->info.namaBuilding << " dihancurkan beserta " << hapus << " unit.\n";
    delete b;
}
