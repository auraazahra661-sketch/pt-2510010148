# Rancangan Top-Down: Kas Organisasi Mahasiswa

Nama / NPM: ...
Tema: Kas Organisasi Mahasiswa

## 1. Masalah dan pengguna

Bendahara organisasi mahasiswa sering mencatat uang kas di buku atau pesan obrolan, sehingga catatan mudah hilang dan saldo sulit dihitung. Program konsol ini dipakai bendahara untuk mencatat uang masuk dan keluar, melihat daftar transaksi, menghitung saldo, dan merekap per jenis. Program dianggap selesai jika semua menu berjalan, masukan salah ditolak, pengeluaran tidak bisa melebihi saldo, dan data tetap ada setelah program ditutup lalu dibuka lagi.

## 2. Data yang disimpan

Satu struct `Transaksi` per catatan, disimpan dalam larik `daftar[MAKS]` dengan `jumlah` terpakai.

| Larik, ruang, atau variabel | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| hari, bulan, tahun | int | tanggal transaksi | tidak |
| jenis | int | 1 = masuk, 2 = keluar | tidak |
| jumlah (struct) | int | rupiah, 1 sampai 1.000.000.000 | tidak |
| keterangan | string | uraian, boleh berspasi | tidak |
| daftar[MAKS] | Transaksi[] | semua transaksi, MAKS = 100 | ya |
| jumlah (main) | int | banyak transaksi terpakai | ya |

Format satu baris berkas: `hari bulan tahun jenis jumlah keterangan`
Contoh: `1 9 2026 1 500000 Iuran anggota September`

## 3. Bagan hierarki

```
main
|- bacaBulat
|- catatTransaksi
|    |- bacaBulat
|    |- hariMaksimum
|    |- hitungTotal
|    |- bacaTeks
|- tampilkanTransaksi
|    |- cetakBaris
|- tampilkanSaldo
|    |- hitungTotal
|- rekapPerJenis
|    |- hitungTotal
|- cariTransaksi          (fitur tambahan, Pertemuan 16)
|    |- bacaTeks
|    |- hurufKecil
|    |- cetakBaris
|- muatDaftar             (berkas, Pertemuan 16)
|    |- hariMaksimum
|- simpanDaftar           (berkas, Pertemuan 16)
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| main | Menjalankan menu utama berulang sampai pilihan 0. | - | int (0) | 1 |
| bacaBulat | Membaca bilangan bulat dalam rentang sampai sah. | label, bawah, atas | int | 2 |
| bacaTeks | Membaca teks yang tidak boleh kosong. | label | string | 2 |
| hariMaksimum | Menentukan jumlah hari dalam satu bulan. | bulan, tahun | int | 2 |
| hitungTotal | Menjumlahkan transaksi satu jenis. | const daftar[], jumlah, jenis | long long | 2 |
| cetakBaris | Mencetak satu transaksi. | const& t, nomor | void | 2 |
| catatTransaksi | Menambah satu transaksi yang sah ke daftar. | daftar[], int& jumlah | void | 2 |
| tampilkanTransaksi | Menampilkan semua transaksi. | const daftar[], jumlah | void | 2 |
| tampilkanSaldo | Menampilkan total masuk, keluar, dan saldo. | const daftar[], jumlah | void | 2 |
| rekapPerJenis | Menampilkan banyak dan total tiap jenis. | const daftar[], jumlah | void | 2 |
| cariTransaksi | Mencari transaksi berdasarkan kata pada keterangan. | const daftar[], jumlah | void | 3 |
| hurufKecil | Mengubah teks menjadi huruf kecil. | teks | string | 3 |
| muatDaftar | Memuat transaksi dari berkas. | daftar[], nama_berkas | int | 3 |
| simpanDaftar | Menyimpan transaksi ke berkas. | const daftar[], jumlah, nama_berkas | bool | 3 |

## 5. Rencana tahap

1. main dan semua stub: Menu bisa dipilih, tiap pilihan mencetak nama fungsinya.
2. bacaBulat, bacaTeks, hariMaksimum, hitungTotal, cetakBaris, catatTransaksi, tampilkanTransaksi, tampilkanSaldo, rekapPerJenis: Empat fitur inti berjalan.
3. muatDaftar, simpanDaftar, cariTransaksi: Data tersimpan dan bisa dicari.

## 6. Uji yang direncanakan

- Jalan normal: catat masuk 500000 lalu keluar 75000; saldo tampil 425000.
- Salah tipe: ketik abc pada Pilihan atau Jumlah; ditolak dan ditanya ulang.
- Batas: daftar kosong menampilkan "Belum ada transaksi"; daftar penuh ditolak; keluar melebihi saldo ditolak.
- Perubahan larik: setelah mencatat, transaksi muncul di daftar; pada Pertemuan 16 tetap ada setelah program dibuka lagi.
