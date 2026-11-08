
// SiNilai v0.6: program dengan validasi input.
// Mengolah banyak mahasiswa, menghitung nilai, dan membuat laporan kelas.

#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const double BOBOT_KEHADIRAN = 0.10;
    const double BOBOT_MINGGUAN = 0.45;
    const double BOBOT_UTS = 0.25;
    const double BOBOT_UAS = 0.20;

    int jumlah_mahasiswa = 0;

    cout << "=== SiNilai v0.6 ===\n";
    cout << "Jumlah mahasiswa (1-1000): ";
    cin >> jumlah_mahasiswa;

    // TODO 1: validasi jumlah mahasiswa
    while (cin.fail() || jumlah_mahasiswa < 1 || jumlah_mahasiswa > 1000) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Jumlah harus berupa bilangan bulat 1 sampai 1000.\n";
        cout << "Coba lagi: ";
        cin >> jumlah_mahasiswa;
    }

    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    double total_nilai = 0;
    int jumlah_lulus = 0;

    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    double nilai_tertinggi = -1;
    string nama_tertinggi;

    for (int i = 1; i <= jumlah_mahasiswa; i++) {
        string nama;
        string npm;

        double kehadiran = 0;
        double mingguan = 0;
        double uts = 0;
        double uas = 0;

        cout << "\n--- Mahasiswa ke-" << i
             << " dari " << jumlah_mahasiswa << " ---\n";

        // TODO 2: validasi nama
        bool sah = false;

        do {
            cout << "Nama      : ";
            getline(cin, nama);

            bool ada_isi = false;
            bool ada_angka = false;

            for (string::size_type j = 0; j < nama.length(); j++) {
                unsigned char karakter =
                    static_cast<unsigned char>(nama[j]);

                if (!isspace(karakter)) {
                    ada_isi = true;
                }

                if (isdigit(karakter)) {
                    ada_angka = true;
                }
            }

            if (!ada_isi) {
                cout << "Nama tidak boleh kosong atau hanya spasi.\n";
            } else if (ada_angka) {
                cout << "Nama tidak boleh mengandung angka.\n";
            } else {
                sah = true;
            }

        } while (!sah);

        // TODO 3: merapikan nama
        bool awal_kata = true;

        for (string::size_type j = 0; j < nama.length(); j++) {
            unsigned char karakter =
                static_cast<unsigned char>(nama[j]);

            if (isspace(karakter)) {
                awal_kata = true;
            } else if (awal_kata) {
                nama[j] = static_cast<char>(toupper(karakter));
                awal_kata = false;
            } else {
                nama[j] = static_cast<char>(tolower(karakter));
            }
        }

        cout << "Nama Tersimpan : " << nama << "\n";

        cout << "NPM       : ";
        cin >> npm;

        // TODO 4: validasi kehadiran
        cout << "Kehadiran (0-100): ";
        cin >> kehadiran;

        while (cin.fail() || kehadiran < 0 || kehadiran > 100) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Harus berupa angka 0 sampai 100.\n";
            cout << "Kehadiran: ";
            cin >> kehadiran;
        }

        // TODO 5: validasi mingguan
        cout << "Mingguan (0-100): ";
        cin >> mingguan;

        while (cin.fail() || mingguan < 0 || mingguan > 100) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Harus berupa angka 0 sampai 100.\n";
            cout << "Mingguan: ";
            cin >> mingguan;
        }

        cout << "UTS (0-100): ";
        cin >> uts;

        while (cin.fail() || uts < 0 || uts > 100) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Harus berupa angka 0 sampai 100.\n";
            cout << "UTS: ";
            cin >> uts;
        }

        cout << "UAS (0-100): ";
        cin >> uas;

        while (cin.fail() || uas < 0 || uas > 100) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Harus berupa angka 0 sampai 100.\n";
            cout << "UAS: ";
            cin >> uas;
        }

        // Membersihkan Enter setelah input UAS
        cin.ignore(1000, '\n');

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

        // Menampilkan kartu nilai
        cout << "  " << left << setw(20) << nama
             << right << setw(7) << nilai_akhir
             << "  " << left << setw(3) << huruf_mutu;

        if (lulus) {
            cout << "Lulus\n";
        } else {
            cout << "Belum lulus\n";
        }

        // Menghitung rekap kelas
        total_nilai += nilai_akhir;

        if (lulus) {
            jumlah_lulus++;
        }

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

        if (nilai_akhir > nilai_tertinggi) {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }
    }

    // Rekap kelas
    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : "
         << total_nilai / jumlah_mahasiswa << "\n";
    cout << "Tertinggi        : "
         << nama_tertinggi << " (" << nilai_tertinggi << ")\n";

    cout << "\nSebaran huruf mutu:\n";

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;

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

        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }

        cout << " " << banyak << "\n";
    }

    return 0;
}
