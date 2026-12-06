# Rancangan Top-Down: Peminjaman Buku Perpustakaan Mini

Rancangan ini ditulis SEBELUM `perpustakaan.cpp` dibuat; kode hanya mengikuti apa yang sudah
diputuskan di sini.

## 1. Masalah dan pengguna

Petugas perpustakaan mini melayani anggota satu per satu: anggota meminjam buku, mengembalikan
buku (kadang terlambat dan kena denda), dan petugas perlu tahu buku apa yang sedang kosong di
rak. Di akhir hari petugas ingin laporan: berapa kali tiap buku dipinjam, berapa eksemplar
masih di luar, total denda yang terkumpul, dan buku terpopuler. Pengguna: satu petugas, di satu
komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu judul buku)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `judul[MAKS_BUKU]` | `string` | judul buku | tidak |
| `tarif[MAKS_BUKU]` | `int` | denda per hari terlambat (rupiah) | tidak |
| `tersedia[MAKS_BUKU]` | `int` | eksemplar yang ada di rak | ya, berkurang saat dipinjam, bertambah saat dikembalikan |
| `keluar[MAKS_BUKU]` | `int` | eksemplar yang sedang dipinjam | ya, kebalikan `tersedia` |
| `riwayat[MAKS_BUKU]` | `int` | total peminjaman sejak program dibuka | ya, hanya bertambah saat dipinjam |
| `jumlah_buku` | `int` | banyaknya judul terpakai (6 dari daya tampung 10) | tidak |
| `total_denda` | `int` | denda terkumpul (variabel lokal `main`, bukan global) | ya, bertambah saat buku terlambat dikembalikan |

## 3. Bagan hierarki

```
main
 |- bacaBulat              (tingkat 2, dipakai main dan fungsi tingkat 1)
 |- tampilkanKatalog       (tingkat 1)
 |- pinjamBuku             (tingkat 1)
 |    |- tampilkanKatalog
 |    |- bacaBulat
 |- kembalikanBuku         (tingkat 1)
 |    |- bacaBulat
 |    |- hitungDenda       (tingkat 2)
 |- cetakLaporan           (tingkat 1)
      |- indeksTerpopuler  (tingkat 2)
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: katalog, pinjam, kembalikan, laporan, selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `tampilkanKatalog(judul, tersedia, keluar, jumlah)` | Mencetak daftar buku bernomor dengan eksemplar di rak dan yang keluar | tiga larik dan jumlah, hanya dibaca (`const`) | `void` | 2 |
| `pinjamBuku(judul, tersedia, keluar, riwayat, jumlah)` | Satu peminjaman: pilih buku, kurangi rak, tambah keluar dan riwayat | `judul` `const`; `tersedia`, `keluar`, `riwayat` diubah | `void` | 3 |
| `kembalikanBuku(judul, tarif, tersedia, keluar, jumlah)` | Satu pengembalian: pilih buku, isi hari terlambat, hitung denda, pulihkan rak | `judul`, `tarif` `const`; `tersedia`, `keluar` diubah | `int` denda | 3 |
| `hitungDenda(hari, tarif)` | Menghitung denda = hari terlambat x tarif | dua `int` | `int` denda | 3 |
| `cetakLaporan(judul, riwayat, keluar, jumlah, total_denda)` | Mencetak peminjaman tiap buku, total, denda, dan buku terpopuler | tiga larik `const`, jumlah, total denda | `void` | 2 |
| `indeksTerpopuler(riwayat, jumlah)` | Indeks buku dengan riwayat terbanyak | larik `const` dan jumlah | `int` indeks | 2 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): `main` lengkap, semua fungsi stub. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `tampilkanKatalog`, `cetakLaporan`, `indeksTerpopuler`. Menu 1 dan 4 sudah benar.
3. Tahap 3: `pinjamBuku`, `kembalikanBuku`, `hitungDenda`. Semua menu bekerja; uji dengan empat uji di bagian 6.

## 6. Uji yang direncanakan

1. Pinjam Basis Data (nomor 2) sekali: rak Basis Data turun dari 2 menjadi 1, keluar menjadi 1.
2. Pinjam Basis Data dua kali lagi: yang kedua berhasil (rak 0), yang ketiga ditolak karena
   semua eksemplar sedang dipinjam.
3. Kembalikan Pemrograman C++ (tarif 2000) yang terlambat 3 hari: denda 6000 dan rak pulih;
   mengembalikan Akuntansi Dasar yang tidak sedang dipinjam ditolak.
4. Ketik `abc` dan angka di luar rentang (misalnya 9) pada menu utama: ditolak dan diminta ulang;
   masukan yang habis di tengah jalan menghentikan program, bukan perulangan tanpa akhir.

### Hasil uji (dijalankan dengan `perpustakaan.cpp` tahap 3)

1. Lulus: "Berhasil meminjam Basis Data. Sisa di rak: 1"; katalog menunjukkan Rak 1, Keluar 1.
2. Lulus: peminjaman kedua "Sisa di rak: 0"; ketiga "Semua eksemplar Basis Data sedang dipinjam."
3. Lulus: "Pemrograman C++ dikembalikan. Denda: 6000"; "Akuntansi Dasar tidak sedang dipinjam."
4. Lulus: `abc`, `9`, `-1` masing-masing ditolak dengan "Harus bilangan bulat 0 sampai 4";
   masukan habis mencetak "Masukan habis, program berhenti." dan program selesai.

Laporan setelah uji 2 dan 3: total peminjaman 3, belum kembali 2, total denda 6000,
terpopuler Basis Data (2 kali). Build: `g++ -std=c++20 -Wall -Wextra -Wpedantic` tanpa error dan warning.
