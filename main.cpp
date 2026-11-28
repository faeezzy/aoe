#include "aoe.h"


// MENU

int main() {
    ListBuilding L;
    createListBuilding(L);
    Resource res = { 500, 500 };
    int pil;
    do {
        cout << "\n=== AoE Production Queue ===  Food: " << res.food << "  Wood: " << res.wood << "\n"
             << "1. Bangun Building\n2. Latih Unit\n3. Proses Tick\n4. Batalkan Unit di Antrean\n"
             << "5. Lihat Building & Unit\n6. Cari Unit\n7. Hancurkan Building\n8. Kumpulkan Resource\n0. Keluar\n"
             << "Pilihan: ";
        cin >> pil;
        if (pil == 1) {
            for (int i = 0; i < JML_BUILDING; i++)
                cout << i + 1 << ". " << katalogBuilding[i].nama << " (" << katalogBuilding[i].wood << " wood)\n";
            int j; cout << "Pilih: "; cin >> j;
            buildBuilding(L, res, j - 1);
        } else if (pil == 2) {
            showAll(L);
            int id, j;
            cout << "ID Building: "; cin >> id;
            for (int i = 0; i < JML_UNIT; i++)
                cout << i + 1 << ". " << katalogUnit[i].nama << " (F" << katalogUnit[i].food
                     << " W" << katalogUnit[i].wood << ", " << katalogUnit[i].waktu << " tick)\n";
            cout << "Pilih unit: "; cin >> j;
            trainUnit(L, res, id, j - 1);
        } else if (pil == 3) {
            int n; cout << "Berapa tick: "; cin >> n;
            processTick(L, n);
        } else if (pil == 4) {
            int id, s; cout << "ID Building: "; cin >> id; cout << "Slot: "; cin >> s;
            cancelSlot(L, res, id, s);
        } else if (pil == 5) {
            showAll(L);
        } else if (pil == 6) {
            string n; cout << "Nama unit: "; cin >> n;
            searchUnit(L, n);
        } else if (pil == 7) {
            int id; cout << "ID Building: "; cin >> id;
            destroyBuilding(L, id);
        } else if (pil == 8) {
            res.food += 100; res.wood += 100;
            cout << "Villager mengumpulkan +100 food, +100 wood.\n";
        }
    } while (pil != 0);
    return 0;
}
