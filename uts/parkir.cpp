// UTS Praktikum Paket A: Parkir Kampus.
// Lengkapi TODO 1 sampai TODO 6 sesuai lembar soal. Bagian yang sudah ada jangan diubah kecuali diminta.
// Bangun dengan baseline kelas; program harus bebas warning. Uji dengan: ./parkir < contoh_masukan.txt
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
 
using namespace std;
 
int main() {
    const int TARIF_AWAL_MOTOR = 2000;
    const int TARIF_LANJUT_MOTOR = 1000;
    const int MAKS_MOTOR = 10000;
    const int TARIF_AWAL_MOBIL = 5000;
    const int TARIF_LANJUT_MOBIL = 3000;
    const int MAKS_MOBIL = 30000;
 
    int jumlah = 0;
    cout << "=== Parkir Kampus ===\n";
    cout << "Jumlah kendaraan: ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1) {           // contoh pembacaan aman; pakai pola ini untuk durasi
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Jumlah kendaraan: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');
 
    cout << fixed << setprecision(2);
 
    int total = 0;
    int banyak_motor = 0;
    int banyak_mobil = 0;
    // TODO 5a: penampung biaya tertinggi (mulai -1) dan plat pemiliknya.
    int biaya_tertinggi = -1;
    string plat_tertinggi;
 
    for (int i = 1; i <= jumlah; i++) {
        string plat;
        char jenis = ' ';
        int durasi = 0;
 
        cout << "\n--- Kendaraan ke-" << i << " dari " << jumlah << " ---\n";
 
        // TODO 1: baca plat dengan getline sampai sah, lalu ubah menjadi huruf besar.
        bool plat_sah = false;
        do {
            cout << "Plat nomor : ";
            if (!getline(cin, plat)) {
                return 1;                        // masukan habis: berhenti, jangan berputar
            }
            plat_sah = false;
            for (char c : plat) {                // sah bila ada minimal satu karakter bukan spasi
                if (!isspace(static_cast<unsigned char>(c))) {
                    plat_sah = true;
                }
            }
            if (!plat_sah) {
                cout << "Plat tidak boleh kosong.\n";
            }
        } while (!plat_sah);
        for (char &c : plat) {
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        }
 
        // TODO 2: baca jenis, jadikan huruf besar, ulangi selama bukan 'M' atau 'R'.
        cout << "Jenis (M/R): ";
        cin >> jenis;
        if (!cin) {
            return 1;
        }
        cin.ignore(1000, '\n');
        jenis = static_cast<char>(toupper(static_cast<unsigned char>(jenis)));
        while (jenis != 'M' && jenis != 'R') {
            cout << "Hanya M (motor) atau R (roda empat). Jenis (M/R): ";
            cin >> jenis;
            if (!cin) {
                return 1;
            }
            cin.ignore(1000, '\n');
            jenis = static_cast<char>(toupper(static_cast<unsigned char>(jenis)));
        }
 
        // TODO 3: baca durasi dengan aman (bilangan bulat 1 sampai 24).
        cout << "Durasi (jam, 1-24): ";
        cin >> durasi;
        while (cin.fail() || durasi < 1 || durasi > 24) {
            if (cin.eof()) {
                return 1;
            }
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Harus bilangan bulat 1 sampai 24. Durasi (jam): ";
            cin >> durasi;
        }
        cin.ignore(1000, '\n');
 
        // TODO 4: hitung biaya dan tentukan nama_jenis.
        int biaya = 0;
        string nama_jenis;
        if (jenis == 'M') {
            nama_jenis = "Motor";
            biaya = TARIF_AWAL_MOTOR + (durasi - 1) * TARIF_LANJUT_MOTOR;
            if (biaya > MAKS_MOTOR) {
                biaya = MAKS_MOTOR;
            }
            banyak_motor++;
        } else {
            nama_jenis = "Mobil";
            biaya = TARIF_AWAL_MOBIL + (durasi - 1) * TARIF_LANJUT_MOBIL;
            if (biaya > MAKS_MOBIL) {
                biaya = MAKS_MOBIL;
            }
            banyak_mobil++;
        }
 
        cout << "  " << left << setw(12) << plat << setw(8) << nama_jenis
             << right << setw(4) << durasi << " jam" << setw(9) << biaya << "\n";
 
        total += biaya;
        // TODO 5b: perbarui biaya tertinggi dan plat pemiliknya bila biaya ini lebih tinggi.
        if (biaya > biaya_tertinggi) {
            biaya_tertinggi = biaya;
            plat_tertinggi = plat;
        }
    }
 
    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah kendaraan : " << jumlah << "\n";
    cout << "Motor            : " << banyak_motor << "\n";
    cout << "Mobil            : " << banyak_mobil << "\n";
    cout << "Total pendapatan : " << total << "\n";
    cout << "Rata-rata biaya  : " << static_cast<double>(total) / jumlah << "\n";
    // TODO 5c
    cout << "Tertinggi        : " << plat_tertinggi << " (" << biaya_tertinggi << ")\n";
 
    cout << "\nSebaran jenis:\n";
    // TODO 6: dua baris batang dengan perulangan bersarang.
    for (int baris = 0; baris < 2; baris++) {
        string label = (baris == 0) ? "Motor" : "Mobil";
        int banyak = (baris == 0) ? banyak_motor : banyak_mobil;
        cout << left << setw(6) << label << "| ";
        for (int k = 0; k < banyak; k++) {
            cout << '#';
        }
        cout << ' ' << banyak << "\n";
    }
 
    return 0;
}
 