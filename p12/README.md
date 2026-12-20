# P12 Rekursi

Folder kode Pertemuan 12 Pemrograman Terstruktur. Studi kasus tersendiri (Laboratorium Rekursi), bukan SiNilai.

## Isi

| Berkas | Kegunaan |
|---|---|
| `faktorial.cpp` | Base case dan recursive case; `faktorialJejak` mencetak urutan masuk dan keluar tiap pemanggilan; 13! meluap dari `int` |
| `tanpa_base_case.cpp` | Base case yang tidak pernah tercapai (`faktorial(-1)`) dan rekursi tanpa base case (`-Winfinite-recursion`); program mati setelah sekitar 43 ribu pemanggilan; `endl` supaya keluaran sebelum mati tidak hilang |
| `fibonacci.cpp` | Dua pemanggilan diri membentuk pohon; penghitung panggilan lewat referensi: fib(30) = 2.692.537 panggilan vs 29 putaran perulangan |
| `rekursi_lain.cpp` | Cetak biner (cetak sesudah pemanggilan diri), hitung mundur (cetak sebelum), jumlah dan terbesar larik, balik teks dengan dua indeks |
| `lab_rekursi_awal.cpp` | Starter Laboratorium Rekursi: menu lengkap; `bacaBulat`, `faktorial`, `jumlahDeret` sudah jadi; TODO 1 sampai 4: `pangkat`, `palindrom`, `hanoi`, `cariBiner` |
| `contoh_masukan.txt` | Satu sesi menu yang mencoba semua pilihan |
| `.vscode/`, `.gitignore` | Sama dengan pertemuan sebelumnya |

## Fungsi Laboratorium Rekursi

| Fungsi | Base case | Recursive case | Status |
|---|---|---|---|
| `faktorial(n)` | `n <= 1` beri 1 | `n * faktorial(n - 1)` | sudah jadi |
| `jumlahDeret(n)` | `n == 0` beri 0 | `n + jumlahDeret(n - 1)` | sudah jadi |
| `pangkat(basis, n)` | `n == 0` beri 1 | `basis * pangkat(basis, n - 1)` | TODO 1 |
| `palindrom(s, kiri, kanan)` | `kiri >= kanan` beri true; ujung beda beri false | `palindrom(s, kiri + 1, kanan - 1)` | TODO 2 |
| `hanoi(n, dari, ke, bantu, langkah&)` | `n == 0` tidak melakukan apa-apa | pindah n-1 ke bantu, cetak langkah, pindah n-1 ke tujuan | TODO 3 |
| `cariBiner(a, kiri, kanan, dicari)` | `kiri > kanan` beri -1; `a[tengah] == dicari` beri tengah | cari di separuh kiri atau kanan | TODO 4 |

Uji dengan `./lab_rekursi < contoh_masukan.txt`: 4! = 24 dan deret 10, 2^9 = 512, kasur bukan dan katak adalah
palindrom, Hanoi 3 cakram 7 langkah, 27 di indeks 4, 30 tidak ada.

## Yang dikumpulkan mahasiswa

Folder `p12` di repository `pt-NPM` berisi `lab_rekursi.cpp`. Lihat Modul Pertemuan 12 bagian E.

## Deklarasi AI

Tuliskan AI yang digunakan, prompt, dan umpan balik AI

menggunakan chatgpt lagi untuk belajar mempush ke github melalui git bash untuk isi gitbash yang saya tulis atau pahami seperti berikut 
Lenovo LOQ@Arr MINGW64 ~/Documents/pt-2510010319 (main)
$ git status
On branch main
Your branch is up to date with 'origin/main'.

Untracked files:
  (use "git add <file>..." to include in what will be committed)
        p12/

nothing added to commit but untracked files present (use "git add" to track)

Lenovo LOQ@Arr MINGW64 ~/Documents/pt-2510010319 (main)
$ git add p12
warning: in the working copy of 'p12/README.md', LF will be replaced by CRLF the next time Git touches it
warning: in the working copy of 'p12/lab_rekursi.cpp', LF will be replaced by CRLF the next time Git touches it

Lenovo LOQ@Arr MINGW64 ~/Documents/pt-2510010319 (main)
$ git add p12

Lenovo LOQ@Arr MINGW64 ~/Documents/pt-2510010319 (main)
$ git commit -m "Tugas Pertemuan P12 (Terlambat)"
[main ea861a9] Tugas Pertemuan P12 (Terlambat)
 2 files changed, 194 insertions(+)
 create mode 100644 p12/README.md
 create mode 100644 p12/lab_rekursi.cpp

Lenovo LOQ@Arr MINGW64 ~/Documents/pt-2510010319 (main)
$ git push origin main
Enumerating objects: 6, done.
Counting objects: 100% (6/6), done.
Delta compression using up to 12 threads
Compressing objects: 100% (5/5), done.
Writing objects: 100% (5/5), 2.98 KiB | 2.98 MiB/s, done.
Total 5 (delta 1), reused 0 (delta 0), pack-reused 0 (from 0)
remote: Resolving deltas: 100% (1/1), completed with 1 local object.
To https://github.com/Yaa-star/pt-2510010319.git
   fd9f1de..ea861a9  main -> main

Lenovo LOQ@Arr MINGW64 ~/Documents/pt-2510010319 (main)
