# Catatan Singkat Tugas Besar: Kas Organisasi Mahasiswa

Nama / NPM: ...
Tema: Kas Organisasi Mahasiswa
Berkas: `kas.cpp`, `kas.txt`
Tautan GitHub (folder tugas_besar): ...
Tautan video demo (YouTube, tidak publik): ...
Nomor kartu tantangan: ...

## 1. Apa yang dikerjakan program

Program membantu bendahara organisasi mahasiswa mencatat uang kas masuk dan keluar. Versi akhir bisa mencatat transaksi, menampilkan daftar, menghitung saldo, merekap per jenis, mencari keterangan, serta menyimpan data ke berkas teks.

## 2. Cara kerja singkat

- Data: struct `Transaksi` dengan ruang hari, bulan, tahun, jenis, jumlah, keterangan; disimpan di `daftar[MAKS]`, jumlah terpakai `jumlah`.
- Alur: saat dibuka program memuat `kas.txt`; menu berulang sampai 0; saat selesai daftar disimpan.
- Fungsi inti (Pertemuan 15): catatTransaksi, tampilkanTransaksi, tampilkanSaldo, rekapPerJenis.
- Fitur tambahan (Pertemuan 16): cariTransaksi.

## 3. Yang berubah dari Pertemuan 15 ke Pertemuan 16

Ditambahkan muatDaftar, simpanDaftar, cariTransaksi, dan fungsi pembantu hurufKecil. Rancangan awal tidak diganti.

## 4. Uji yang dilakukan dan hasilnya

| Uji | Masukan | Hasil yang diharapkan | Hasil sebenarnya |
|---|---|---|---|
| Jalan normal | enam transaksi | tersimpan di kas.txt | sesuai |
| Salah tipe | `abc` dan `12abc` pada Pilihan | ditolak, ditanya ulang | sesuai |
| Batas | daftar kosong / MAKS = 3 / keluar melebihi saldo | ada pesan, program tetap jalan | sesuai |
| Berkas | tutup lalu buka lagi | data masih ada | sesuai |

## 5. Yang belum selesai atau masih salah

- Transaksi belum bisa diubah atau dihapus dari menu.
- Daftar tidak diurutkan menurut tanggal.
- Saldo dicek dari seluruh transaksi, bukan saldo pada tanggal transaksi itu.
- Jika berkas berisi baris rusak atau lebih dari MAKS baris, baris yang tidak dimuat akan hilang saat disimpan.

## 6. Deklarasi penggunaan AI

