// Peminjaman Buku Perpustakaan Mini, tahap 3 (lengkap): semua fungsi pada bagan hierarki
// rancangan.md sudah dirinci. main tidak berubah sejak tahap 1.
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BUKU = 10;

// Tingkat 1: sub-masalah yang dipanggil main
void tampilkanKatalog(const string judul[], const int tersedia[], const int keluar[], int jumlah);
void pinjamBuku(const string judul[], int tersedia[], int keluar[], int riwayat[], int jumlah);
int kembalikanBuku(const string judul[], const int tarif[], int tersedia[], int keluar[], int jumlah);
void cetakLaporan(const string judul[], const int riwayat[], const int keluar[], int jumlah, int total_denda);
// Tingkat 2: pembantu
int bacaBulat(string label, int bawah, int atas);
int hitungDenda(int hari, int tarif);
int indeksTerpopuler(const int riwayat[], int jumlah);

int main() {
    string judul[MAKS_BUKU] = {"Algoritma Dasar", "Basis Data", "Jaringan Komputer",
                               "Akuntansi Dasar", "Pemrograman C++", "Struktur Data"};
    int tarif[MAKS_BUKU] = {1000, 1500, 1000, 500, 2000, 1500};    // denda per hari (rupiah)
    int tersedia[MAKS_BUKU] = {3, 2, 2, 4, 3, 2};                  // eksemplar di rak
    int keluar[MAKS_BUKU] = {};                                    // eksemplar sedang dipinjam
    int riwayat[MAKS_BUKU] = {};                                   // total peminjaman sejak dibuka
    int jumlah_buku = 6;
    int total_denda = 0;

    int pilihan = 0;
    do {
        cout << "\n=== Perpustakaan Mini ===\n";
        cout << "1. Lihat katalog\n";
        cout << "2. Pinjam buku\n";
        cout << "3. Kembalikan buku\n";
        cout << "4. Laporan\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanKatalog(judul, tersedia, keluar, jumlah_buku);
                break;
            case 2:
                pinjamBuku(judul, tersedia, keluar, riwayat, jumlah_buku);
                break;
            case 3:
                total_denda += kembalikanBuku(judul, tarif, tersedia, keluar, jumlah_buku);
                break;
            case 4:
                cetakLaporan(judul, riwayat, keluar, jumlah_buku, total_denda);
                break;
            default:
                cout << "Perpustakaan ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

// Mencetak daftar buku bernomor 1 sampai jumlah beserta eksemplar di rak dan yang sedang keluar.
void tampilkanKatalog(const string judul[], const int tersedia[], const int keluar[], int jumlah) {
    cout << "\nNo  Judul               Rak  Keluar\n";
    for (int i = 0; i < jumlah; i++) {
        cout << setw(2) << i + 1 << "  " << left << setw(18) << judul[i]
             << right << setw(4) << tersedia[i] << setw(8) << keluar[i] << "\n";
    }
}

// Satu peminjaman: pilih buku, tolak kalau rak kosong, kalau ada kurangi rak lalu catat.
void pinjamBuku(const string judul[], int tersedia[], int keluar[], int riwayat[], int jumlah) {
    tampilkanKatalog(judul, tersedia, keluar, jumlah);
    int nomor = bacaBulat("Nomor buku (0 batal)", 0, jumlah);
    if (nomor == 0) {
        cout << "Peminjaman dibatalkan.\n";
        return;
    }
    int i = nomor - 1;                              // nomor buku 1..jumlah, indeks 0..jumlah-1
    if (tersedia[i] == 0) {
        cout << "Semua eksemplar " << judul[i] << " sedang dipinjam.\n";
    } else {
        tersedia[i]--;
        keluar[i]++;
        riwayat[i]++;
        cout << "Berhasil meminjam " << judul[i] << ". Sisa di rak: " << tersedia[i] << "\n";
    }
}

// Satu pengembalian: pilih buku yang memang sedang keluar, tanya hari terlambat, hitung denda.
// Mengembalikan denda untuk perpustakaan ini (0 kalau tepat waktu atau dibatalkan).
int kembalikanBuku(const string judul[], const int tarif[], int tersedia[], int keluar[], int jumlah) {
    int nomor = bacaBulat("Nomor buku yang dikembalikan (0 batal)", 0, jumlah);
    if (nomor == 0) {
        cout << "Pengembalian dibatalkan.\n";
        return 0;
    }
    int i = nomor - 1;
    if (keluar[i] == 0) {
        cout << judul[i] << " tidak sedang dipinjam.\n";
        return 0;
    }
    int hari = bacaBulat("Terlambat berapa hari (0 jika tepat waktu)", 0, 365);
    int denda = hitungDenda(hari, tarif[i]);
    keluar[i]--;
    tersedia[i]++;
    cout << judul[i] << " dikembalikan. Denda: " << denda << "\n";
    return denda;
}

// Laporan seluruh peminjaman sejak program dibuka, termasuk buku terpopuler.
void cetakLaporan(const string judul[], const int riwayat[], const int keluar[], int jumlah, int total_denda) {
    int total_pinjam = 0;
    int total_keluar = 0;
    cout << "\n--- Laporan ---\n";
    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(18) << judul[i] << right << setw(3) << riwayat[i]
             << " kali dipinjam, " << keluar[i] << " belum kembali\n";
        total_pinjam += riwayat[i];
        total_keluar += keluar[i];
    }
    cout << "Total peminjaman : " << total_pinjam << "\n";
    cout << "Belum kembali    : " << total_keluar << "\n";
    cout << "Total denda      : " << total_denda << "\n";
    if (total_pinjam > 0) {
        int p = indeksTerpopuler(riwayat, jumlah);
        cout << "Terpopuler       : " << judul[p] << " (" << riwayat[p] << " kali)\n";
    } else {
        cout << "Belum ada peminjaman.\n";
    }
}

// Pembacaan aman bilangan bulat dalam rentang bawah..atas. Masukan bukan angka ditolak dan
// diminta ulang; sisa baris dibuang; kalau masukan habis (EOF) program berhenti, bukan berputar.
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    while (true) {
        cout << label << ": ";
        cin >> n;
        if (cin.eof()) {
            cout << "\nMasukan habis, program berhenti.\n";
            exit(0);
        }
        bool sah = !cin.fail() && n >= bawah && n <= atas;
        cin.clear();
        cin.ignore(1000, '\n');
        if (sah) {
            return n;
        }
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". ";
    }
}

// Denda = hari terlambat x tarif per hari.
int hitungDenda(int hari, int tarif) {
    return hari * tarif;
}

// Indeks buku dengan riwayat peminjaman terbanyak (yang pertama kalau sama).
int indeksTerpopuler(const int riwayat[], int jumlah) {
    int populer = 0;
    for (int i = 1; i < jumlah; i++) {
        if (riwayat[i] > riwayat[populer]) {
            populer = i;
        }
    }
    return populer;
}
