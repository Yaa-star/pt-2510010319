#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// Membaca bilangan dalam rentang [minimum, maksimum]; mengulang jika tidak valid
double bacaAngka(const string& label, double minimum, double maksimum) {
    double nilai;
    while (true) {
        cout << label;
        if (cin >> nilai && nilai >= minimum && nilai <= maksimum) {
            return nilai;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Input tidak valid. Masukkan angka " << minimum
             << " sampai " << maksimum << ".\n";
    }
}

int main() {
    const double BOBOT_KEHADIRAN = 0.10;
    const double BOBOT_MINGGUAN = 0.45;
    const double BOBOT_UTS = 0.25;
    const double BOBOT_UAS = 0.20;

    int jumlah_mahasiswa = 0;

    cout << "=== SiNilai v0.5 ===\n";

    // TODO 1: mengatur tampilan angka menjadi dua desimal
    cout << fixed << setprecision(2);

    while (true) {
        cout << "Jumlah mahasiswa (paling sedikit 1): ";
        if (cin >> jumlah_mahasiswa && jumlah_mahasiswa >= 1) {
            break;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Input tidak valid. Masukkan bilangan bulat >= 1.\n";
    }

    // TODO 2: deklarasi lima penghitung huruf mutu
    double total_nilai = 0;
    int jumlah_lulus = 0;

    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    // TODO 3: deklarasi nilai dan nama tertinggi
    double nilai_tertinggi = -1;
    string nama_tertinggi;

    for (int i = 1; i <= jumlah_mahasiswa; i++) {
        string nama;
        string npm;

        cout << "\n--- Mahasiswa ke-" << i
             << " dari " << jumlah_mahasiswa << " ---\n";

        cout << "Nama      : ";
        getline(cin >> ws, nama);

        cout << "NPM       : ";
        cin >> npm;

        double kehadiran = bacaAngka("Kehadiran : ", 0, 100);
        double mingguan  = bacaAngka("Mingguan  : ", 0, 100);
        double uts       = bacaAngka("UTS       : ", 0, 100);
        double uas       = bacaAngka("UAS       : ", 0, 100);

        double nilai_akhir =
            kehadiran * BOBOT_KEHADIRAN +
            mingguan * BOBOT_MINGGUAN +
            uts * BOBOT_UTS +
            uas * BOBOT_UAS;

        string huruf_mutu;

        if (nilai_akhir >= 80) {
            huruf_mutu = "A";
        } else if (nilai_akhir >= 75) {
            huruf_mutu = "B+";
        } else if (nilai_akhir >= 70) {
            huruf_mutu = "B";
        } else if (nilai_akhir >= 65) {
            huruf_mutu = "C+";
        } else if (nilai_akhir >= 60) {
            huruf_mutu = "C";
        } else if (nilai_akhir >= 40) {
            huruf_mutu = "D";
        } else {
            huruf_mutu = "E";
        }

        bool lulus = nilai_akhir >= 60;

        // TODO 4: menampilkan data mahasiswa dalam satu baris berkolom
        string nama_tampil = nama.substr(0, 19);  // potong agar kolom tetap rapi
        cout << "\n  "
             << left << setw(20) << nama_tampil
             << right << setw(7) << nilai_akhir
             << "  "
             << left << setw(3) << huruf_mutu
             << (lulus ? "Lulus" : "Belum lulus") << "\n";

        total_nilai += nilai_akhir;

        if (lulus) {
            jumlah_lulus++;
        }

        // TODO 5: menghitung jumlah mahasiswa berdasarkan huruf mutu
        switch (huruf_mutu[0]) {
            case 'A':
                jumlah_a++;
                break;
            case 'B':
                jumlah_b++;
                break;
            case 'C':
                jumlah_c++;
                break;
            case 'D':
                jumlah_d++;
                break;
            default:
                jumlah_e++;
                break;
        }

        // TODO 6: mencari mahasiswa dengan nilai tertinggi
        if (nilai_akhir > nilai_tertinggi) {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }
    }

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : "
         << total_nilai / jumlah_mahasiswa << "\n";

    // TODO 7: menampilkan mahasiswa dengan nilai tertinggi
    cout << "Tertinggi        : " << nama_tertinggi
         << " (" << nilai_tertinggi << ")\n";

    cout << "\nSebaran huruf mutu:\n";

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;

        // TODO 8: mengambil jumlah sesuai huruf mutu
        if (huruf == 'A') {
            banyak = jumlah_a;
        } else if (huruf == 'B') {
            banyak = jumlah_b;
        } else if (huruf == 'C') {
            banyak = jumlah_c;
        } else if (huruf == 'D') {
            banyak = jumlah_d;
        } else {
            banyak = jumlah_e;
        }

        cout << huruf << " | ";

        // TODO 9: mencetak batang menggunakan perulangan bersarang
        for (int j = 0; j < banyak; j++) {
            cout << "#";
        }

        cout << " " << banyak << "\n";
    }

    return 0;
}