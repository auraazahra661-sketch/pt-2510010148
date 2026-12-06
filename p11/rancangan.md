# Rancangan Top-Down: Tiket Bioskop

Rancangan ini ditulis sebelum `bioskop.cpp` dibuat; kode hanya mengikuti keputusan di sini.

## 1. Masalah dan pengguna

Sebuah bioskop kecil punya satu studio dengan 20 kursi (4 baris A sampai D, 5 kolom). Petugas loket
melihat denah kursi, memesankan kursi atas nama pembeli, membatalkan pesanan, dan di akhir hari
melihat pendapatan. Baris A dan B berharga 50000, baris C dan D berharga 35000. Pengguna: satu
petugas loket, di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu kursi)

Kursi ke-i berada di baris `i / KOLOM` dan kolom `i % KOLOM`, kodenya misalnya B3.

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `pemesan[MAKS_KURSI]` | `string` | nama pemesan kursi | ya, terisi saat dipesan dan dikosongkan saat batal |
| `terisi[MAKS_KURSI]` | `bool` | `true` bila kursi sudah dipesan | ya |
| `harga[MAKS_KURSI]` | `int` | harga tiket kursi itu (rupiah) | tidak |
| `jumlah` | `int` | banyaknya kursi (`MAKS_KURSI` = 20, semuanya terpakai) | tidak |

Konstanta: `BARIS` = 4, `KOLOM` = 5, `MAKS_KURSI` = `BARIS * KOLOM`.

## 3. Bagan hierarki

```
main
 |- bacaBulat              (tingkat 2)
 |- tampilkanDenah         (tingkat 1)
 |    |- hitungTerisi      (tingkat 2)
 |- pesanKursi             (tingkat 1)
 |    |- tampilkanDenah
 |    |- bacaKursi         (tingkat 2)
 |    |    |- kodeKursi    (untuk pesan kode salah)
 |    |- bacaNama          (tingkat 2)
 |    |- kodeKursi         (tingkat 2)
 |- batalkanPesanan        (tingkat 1)
 |    |- tampilkanDenah
 |    |- bacaKursi
 |    |- kodeKursi
 |- cetakPendapatan        (tingkat 1)
      |- hitungTerisi
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: denah, pesan, batalkan, pendapatan, selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `kodeKursi(i)` | Mengubah indeks kursi menjadi kode seperti B2 | indeks | `string` | 2 |
| `bacaKursi(label, jumlah)` | Membaca kode kursi sampai sah atau dibatalkan | label, jumlah | indeks kursi, atau -1 bila batal | 2 |
| `bacaNama(label)` | Membaca satu baris nama sampai tidak kosong | label | `string` | 2 |
| `hitungTerisi(terisi, jumlah)` | Menghitung banyaknya kursi yang sudah terisi | `terisi` `const`, jumlah | `int` | 2 |
| `tampilkanDenah(terisi, jumlah)` | Mencetak denah kursi dan ringkasan terisi dari total | `terisi` `const`, jumlah | `void` | 2 |
| `pesanKursi(harga, pemesan, terisi, jumlah)` | Memesan satu kursi atas nama pembeli bila masih kosong | `harga` `const`; `pemesan` dan `terisi` diubah | `void` | 3 |
| `batalkanPesanan(harga, pemesan, terisi, jumlah)` | Membatalkan satu pesanan bila kursinya memang terisi | `harga` `const`; `pemesan` dan `terisi` diubah | `void` | 3 |
| `cetakPendapatan(harga, terisi, jumlah)` | Mencetak kursi terisi, kursi kosong, dan total pendapatan | `harga` dan `terisi` `const`, jumlah | `void` | 3 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): konstanta, semua prototipe, `main` lengkap, semua fungsi stub. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `kodeKursi`, `bacaKursi`, `bacaNama`, `hitungTerisi`, `tampilkanDenah`. Menu 1 sudah benar dan masukan salah sudah ditolak.
3. Tahap 3: `pesanKursi`, `batalkanPesanan`, `cetakPendapatan`. Semua menu bekerja; uji dengan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

1. Pesan B3 atas nama Rina: berhasil, harga 50000, denah menandai B3 terisi; pesan B3 lagi: ditolak "sudah dipesan Rina".
2. Batalkan B3: berhasil dan kembalikan 50000, denah kembali kosong; batalkan B3 lagi: ditolak "belum dipesan".
3. Kode kursi `Z9`, `A6`, `A12`, `abc`, dan baris kosong, serta pilihan menu `x`: semuanya ditolak, tidak ada perulangan tanpa akhir.
4. Setelah A1 dipesan Rina (50000) dan D2 dipesan Doni (35000): pendapatan menunjukkan terisi 2, kosong 18, pendapatan 85000.
