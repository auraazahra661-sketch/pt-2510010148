// Tiket Bioskop: denah kursi, pesan, batalkan, pendapatan.
// KERANGKA STUB: main sudah lengkap, semua fungsi masih kosong (TODO).
// Program bisa dikompilasi dan dijalankan; fungsi yang belum diisi hanya
// mengembalikan nilai bawaan agar menu tetap bisa dicoba.
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

using std::cout;
using std::getline;
using std::string;

constexpr int BARIS = 4;
constexpr int KOLOM = 5;
constexpr int MAKS_KURSI = BARIS * KOLOM;   // kursi ke-i: baris i / KOLOM, kolom i % KOLOM

// Tingkat 1: sub-masalah yang dipanggil main
auto tampilkanDenah(const bool terisi[], int jumlah) -> void;
auto pesanKursi(const int harga[], string pemesan[], bool terisi[], int jumlah) -> void;
auto batalkanPesanan(const int harga[], string pemesan[], bool terisi[], int jumlah) -> void;
auto cetakPendapatan(const int harga[], const bool terisi[], int jumlah) -> void;
// Tingkat 2: pembantu (bacaBulat juga dipakai main)
auto bacaBulat(const string& label, int bawah, int atas) -> int;
auto bacaKursi(const string& label, int jumlah) -> int;
auto bacaNama(const string& label) -> string;
auto kodeKursi(int i) -> string;
auto hitungTerisi(const bool terisi[], int jumlah) -> int;

auto main() -> int {
    string pemesan[MAKS_KURSI];
    bool terisi[MAKS_KURSI] = {};
    const int harga[MAKS_KURSI] = {50000, 50000, 50000, 50000, 50000,
                                   50000, 50000, 50000, 50000, 50000,
                                   35000, 35000, 35000, 35000, 35000,
                                   35000, 35000, 35000, 35000, 35000};

    bool lanjut = true;
    while (lanjut) {
        cout << "\n=== Tiket Bioskop ===\n"
             << "1. Lihat denah kursi\n"
             << "2. Pesan kursi\n"
             << "3. Batalkan pesanan\n"
             << "4. Pendapatan\n"
             << "0. Selesai\n";
        const auto pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1: tampilkanDenah(terisi, MAKS_KURSI); break;
            case 2: pesanKursi(harga, pemesan, terisi, MAKS_KURSI); break;
            case 3: batalkanPesanan(harga, pemesan, terisi, MAKS_KURSI); break;
            case 4: cetakPendapatan(harga, terisi, MAKS_KURSI); break;
            default:
                cout << "Loket ditutup. Terima kasih.\n";
                lanjut = false;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Tingkat 2: pembantu
// ---------------------------------------------------------------------------

// Membaca satu baris dan menerimanya hanya bila isinya satu bilangan bulat dalam [bawah, atas].
// Jika masukan habis (EOF), mengembalikan bawah agar tidak berputar tanpa akhir.
auto bacaBulat(const string& label, int bawah, int atas) -> int {
    // TODO: ulangi sampai masukan sah; tolak teks sisa dan nilai di luar rentang.
    (void)label; (void)atas;
    return bawah;   // stub: selalu memilih "bawah" (0 = keluar dari menu)
}

// Membaca kode kursi seperti B3 (huruf baris, angka kolom, huruf besar kecil sama).
// Mengembalikan indeks 0..jumlah-1, atau -1 bila pengguna mengetik 0 (batal) atau masukan habis.
auto bacaKursi(const string& label, int jumlah) -> int {
    // TODO: parse kode (huruf + angka), validasi rentang baris/kolom, ubah ke indeks.
    (void)label; (void)jumlah;
    return -1;   // stub: selalu dianggap batal
}

// Membaca satu baris nama yang tidak kosong. Jika EOF, mengembalikan teks kosong.
auto bacaNama(const string& label) -> string {
    // TODO: ulangi sampai nama tidak kosong.
    (void)label;
    return "";
}

// Mengubah indeks kursi menjadi kode, misalnya 6 menjadi "B2".
auto kodeKursi(int i) -> string {
    // TODO: huruf baris dari i / KOLOM, angka kolom dari i % KOLOM + 1.
    (void)i;
    return "";
}

// Menghitung banyaknya kursi yang sudah terisi.
auto hitungTerisi(const bool terisi[], int jumlah) -> int {
    // TODO: hitung elemen true.
    (void)terisi; (void)jumlah;
    return 0;
}

// ---------------------------------------------------------------------------
// Tingkat 1: sub-masalah
// ---------------------------------------------------------------------------

// Mencetak denah: [ ] kursi kosong, [X] kursi terisi, beserta ringkasan terisi dari total.
auto tampilkanDenah(const bool terisi[], int jumlah) -> void {
    // TODO: cetak LAYAR, nomor kolom, tiap baris dengan huruf, lalu ringkasan.
    (void)terisi; (void)jumlah;
    cout << "[stub] tampilkanDenah belum diimplementasikan\n";
}

// Satu pemesanan: pilih kursi, tolak bila sudah terisi, lalu catat nama pemesan dan cetak harganya.
auto pesanKursi(const int harga[], string pemesan[], bool terisi[], int jumlah) -> void {
    // TODO: tampilkan denah -> bacaKursi -> cek terisi -> bacaNama -> set terisi -> cetak harga.
    (void)harga; (void)pemesan; (void)terisi; (void)jumlah;
    cout << "[stub] pesanKursi belum diimplementasikan\n";
}

// Satu pembatalan: pilih kursi, tolak bila memang belum dipesan, lalu kosongkan dan cetak uang kembali.
auto batalkanPesanan(const int harga[], string pemesan[], bool terisi[], int jumlah) -> void {
    // TODO: tampilkan denah -> bacaKursi -> cek belum terisi -> cetak refund -> kosongkan.
    (void)harga; (void)pemesan; (void)terisi; (void)jumlah;
    cout << "[stub] batalkanPesanan belum diimplementasikan\n";
}

// Mencetak banyaknya kursi terisi dan kosong serta total pendapatan dari kursi terisi.
auto cetakPendapatan(const int harga[], const bool terisi[], int jumlah) -> void {
    // TODO: jumlahkan harga kursi terisi; cetak terisi, kosong, total.
    (void)harga; (void)terisi; (void)jumlah;
    cout << "[stub] cetakPendapatan belum diimplementasikan\n";
}