# P06 Perulangan Lanjutan: Bersarang, break, continue, Debugger, iomanip

Folder kode Pertemuan 6 Pemrograman Terstruktur. Setiap program berpasangan dengan flowchart di modul;
pada perulangan bersarang ada dua panah yang kembali, dan pada break/continue ada panah yang
"memotong jalan".

## Isi

| Berkas | Kegunaan |
|---|---|
| `bersarang_tabel.cpp` | for di dalam for: tabel perkalian dengan kolom lurus (setw) |
| `break_tebak.cpp` | break: berhenti lebih awal begitu tebakan benar, paling banyak 5 kesempatan |
| `continue_remediasi.cpp` | continue: lewati mahasiswa yang nilainya cukup, daftar hanya yang perlu remediasi |
| `rapi_iomanip.cpp` | fixed, setprecision, setw, left, right: keluaran berkolom rapi |
| `debug_rerata.cpp` | Program dengan kesalahan logika yang sengaja ditanam; dicari dengan debugger, bukan dibaca |
| `masukan_debug.txt` | Masukan untuk `debug_rerata`: 3 nilai (80, 70, 90), rata-rata yang benar 80 |
| `sinilai_v05_awal.cpp` | Starter SiNilai v0.5: v0.4 lengkap, lengkapi iomanip, penghitung huruf, tertinggi, sebaran batang |
| `contoh_masukan.txt` | Enam mahasiswa untuk menguji v0.5 |
| `.vscode/launch.json` | Konfigurasi debugger VS Code (gdb MSYS2); tekan F5 pada berkas .cpp yang terbuka |
| `.vscode/settings.json`, `tasks.json`, `.gitignore` | Sama dengan pertemuan sebelumnya |

## Kasus uji SiNilai v0.5 (`./sinilai_v05 < contoh_masukan.txt`)

| Mahasiswa | Komponen | Nilai akhir (2 desimal) | Huruf | Status |
|---|---|---|---|---|
| Siti Aminah | 100, 85.5, 78, 80 | 83.97 | A | Lulus |
| Budi Santoso | 80, 70, 65, 60 | 67.75 | C+ | Lulus |
| Rina Wati | 60, 50, 40, 55 | 49.50 | D | Belum lulus |
| Dewi Lestari | 90, 90, 90, 90 | 90.00 | A | Lulus |
| Eko Prasetyo | 75, 72, 70, 68 | 71.00 | B | Lulus |
| Fajar Nugroho | 30, 20, 35, 25 | 25.75 | E | Belum lulus |

Laporan kelas: 6 mahasiswa, 4 lulus, 2 belum lulus, rata-rata 64.66, tertinggi Dewi Lestari (90.00).
Sebaran huruf: A 2, B 1, C 1, D 1, E 1 (B+ dihitung sebagai B, C+ sebagai C).

Catatan: 83.975 tampil sebagai 83.97, bukan 83.98, karena di dalam komputer 83.975 tersimpan
sebagai 83.97499...; pembulatan mengikuti angka yang tersimpan.

## Debugger

`launch.json` memakai `C:/msys64/ucrt64/bin/gdb.exe` dan program `<nama>.exe` hasil tasks.json.
Di Linux hapus akhiran `.exe` dan ganti `miDebuggerPath` menjadi `/usr/bin/gdb`; di macOS ganti
`MIMode` menjadi `lldb` dan hapus `miDebuggerPath`. Panduan lengkap: `03_Modul/Panduan_Debugger_VS_Code.docx`.

## Yang dikumpulkan mahasiswa

Folder `p06` di repository `pt-NPM` berisi `sinilai_v05.cpp`. Lihat Modul Pertemuan 6 bagian E.

## Deklarasi AI

Tuliskan AI yang digunakan, prompt, dan umpan balik AI

Claude.ai
kenapa di output sebaran huruf mutu nya 0 semua
Kalau sebaran huruf mutu 0 semua, ada dua kemungkinan penyebab. Dari kode yang kamu kirim, logika penghitungnya sendiri benar, jadi penyebabnya hampir pasti ada di input atau di kode yang dijalankan.

1. Kamu menjalankan versi lama (belum dikompilasi ulang)
Ini paling sering terjadi. Setelah mengganti kode, program harus dikompilasi ulang, kalau tidak yang jalan masih .exe lama. Jalankan:

g++ main.cpp -o sinilai
./sinilai

2. Input tidak terbaca dengan benar
Jika cin gagal (misalnya mengetik huruf, atau koma pada desimal seperti 85,5 alih-alih 85.5), variabel nilai tetap 0, sehingga semua mahasiswa menjadi huruf E. Dalam kasus itu yang 0 hanya A sampai D, sedangkan E berisi jumlah mahasiswa. Kalau E juga 0, berarti bagian penghitung memang tidak dieksekusi, yang menguatkan dugaan nomor 1.

3. Salah satu bagian TODO 5 terhapus atau terlewat
Pastikan blok switch (huruf_mutu[0]) ada di dalam loop for mahasiswa, tepat setelah total_nilai += nilai_akhir;, bukan di luar loop.

Supaya jelas, coba input ini:

Jumlah mahasiswa: 2
Nama: Budi, NPM: 1, Kehadiran 90, Mingguan 85, UTS 80, UAS 90
Nama: Ani,  NPM: 2, Kehadiran 50, Mingguan 40, UTS 30, UAS 20

Hasil yang benar: A | # 1 dan E | # 1, sisanya 0.

Kalau setelah kompilasi ulang masih 0 semua, kirim output lengkap beserta input yang kamu ketik, nanti saya telusuri langsung.




Claude adalah AI dan bisa membuat kesalahan. Harap periksa kemb