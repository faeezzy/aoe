# Age of Empires: Production Queue (Tugas Besar Struktur Data)

Replikasi mekanik **production queue** dan **building hierarchy** dari game *Age of Empires* dalam bentuk aplikasi konsol C++. Pemain membangun bangunan militer, melatih unit pada antrean tiap bangunan, memajukan waktu per tick, membatalkan unit, dan menghancurkan bangunan.

## Deskripsi Aplikasi

Pemain memulai dengan **500 food** dan **500 wood**. Setiap bangunan dibangun dengan **175 wood**. Unit yang dilatih langsung memotong resource dan masuk ke antrean bangunan (maksimal **5 unit**). Hanya unit terdepan yang dilatih; setiap tick mengurangi sisa waktunya, dan unit yang selesai pindah ke daftar unit selesai milik bangunan yang sama.

| Bangunan | Biaya | Unit |
|---|---|---|
| Barracks | 175 wood | Militia, Spearman |
| Archery Range | 175 wood | Archer |
| Stable | 175 wood | Knight |

| Unit | HP | Food | Wood | Waktu latih (tick) |
|---|---|---|---|---|
| Militia | 40 | 50 | 0 | 3 |
| Spearman | 45 | 35 | 25 | 3 |
| Archer | 30 | 25 | 45 | 4 |
| Knight | 100 | 60 | 75 | 6 |

Nilai di atas adalah penyederhanaan untuk simulasi dan tidak identik dengan game aslinya.

## Struktur Data

| Struktur | Jenis | Dipakai untuk |
|---|---|---|
| Queue (linked list, `head`/`tail`/`count`) | Linier | Antrean pelatihan tiap bangunan (FIFO) |
| Singly Linked List | Linier | Daftar unit yang sudah selesai dilatih dan daftar bangunan |
| Multi Linked List | Nonlinier | Bangunan (parent) dengan antrean dan unit selesai (child) |

Program hanya memakai `iostream` dan `string`, tanpa pustaka container, tanpa variabel global, dan tanpa `extern`.

## Fitur

1. Bangun Building
2. Latih Unit (dengan validasi jenis bangunan, kapasitas antrean, dan resource)
3. Proses Tick
4. Batalkan Unit di Antrean (slot mana pun, resource dikembalikan)
5. Lihat Building & Unit
6. Cari Unit (berdasarkan nama, tidak membedakan huruf besar-kecil)
7. Hancurkan Building (beserta seluruh unitnya)
8. Kumpulkan Resource (+100 food, +100 wood)
0. Keluar

## Cara Menjalankan

### Dengan g++ (terminal)

```bash
g++ main.cpp aoe.cpp -o aoe
./aoe          # Windows: aoe.exe
```

### Dengan Code::Blocks

1. Buka berkas `aoe.cbp`.
2. Pilih menu **Build and run** (F9).

## Contoh Penggunaan

```
=== AoE Production Queue ===  Food: 500  Wood: 500
Pilihan: 1          (Bangun Building)
Pilih: 1            (Barracks)
Barracks berhasil dibangun (ID 1).

Pilihan: 2          (Latih Unit)
ID Building: 1
Pilih unit: 1       (Militia)
Militia masuk antrean Barracks (slot 1).

Pilihan: 3          (Proses Tick)
Berapa tick: 3
-- Tick 1 --
-- Tick 2 --
-- Tick 3 --
Militia #1 selesai dilatih di Barracks.
```

## Struktur Berkas

| Berkas | Isi |
|---|---|
| `aoe.h` | Tipe bentukan, konstanta, katalog, dan prototipe subprogram |
| `aoe.cpp` | Primitif Queue, SLL, Multi Linked List, dan subprogram mekanik |
| `main.cpp` | Program utama dan menu |
| `COMMIT_LOG.md` | Riwayat perkembangan program |

## Anggota Kelompok

| Nama | NIM |
|---|---|
| Abgi Rahman Ramadani | 103052500088 |
| Faizah Zahra Aqilah | 103052500092 |
| Muhammad Musa Al Ghifari | 103052530009 |

Fakultas Informatika, S1 Sains Data, Telkom University, 2026.
