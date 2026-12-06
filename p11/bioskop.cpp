// Tiket Bioskop: denah kursi, pesan, batalkan, pendapatan.
// Dirancang top-down (lihat rancangan.md): main hanya menu dan pemanggilan fungsi.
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

// Membaca satu baris dan menerimanya hanya bila isinya satu bilangan bulat dalam [bawah, atas].
// Jika masukan habis (EOF), mengembalikan bawah agar tidak berputar tanpa akhir.
auto bacaBulat(const string& label, int bawah, int atas) -> int {
    while (true) {
        cout << label << ": ";
        string baris;
        if (!getline(std::cin, baris)) {
            return bawah;
        }
        std::istringstream aliran(baris);
        int nilai = 0;
        char sisa = 0;
        if ((aliran >> nilai) && !(aliran >> sisa) && nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". ";
    }
}

// Membaca kode kursi seperti B3 (huruf baris, angka kolom, huruf besar kecil sama).
// Mengembalikan indeks 0..jumlah-1, atau -1 bila pengguna mengetik 0 (batal) atau masukan habis.
auto bacaKursi(const string& label, int jumlah) -> int {
    while (true) {
        cout << label << ": ";
        string baris;
        if (!getline(std::cin, baris) || baris == "0") {
            return -1;
        }
        if (baris.size() == 2) {
            const int b = std::toupper(static_cast<unsigned char>(baris[0])) - 'A';
            const int k = baris[1] - '1';
            if (b >= 0 && b < BARIS && k >= 0 && k < KOLOM && b * KOLOM + k < jumlah) {
                return b * KOLOM + k;
            }
        }
        cout << "Kode kursi tidak sah (contoh A1 sampai " << kodeKursi(jumlah - 1) << "). ";
    }
}

// Membaca satu baris nama yang tidak kosong. Jika EOF, mengembalikan teks kosong.
auto bacaNama(const string& label) -> string {
    string baris;
    while (true) {
        cout << label << ": ";
        if (!getline(std::cin, baris)) {
            return "";
        }
        if (!baris.empty()) {
            return baris;
        }
        cout << "Nama tidak boleh kosong. ";
    }
}

// Mengubah indeks kursi menjadi kode, misalnya 6 menjadi "B2".
auto kodeKursi(int i) -> string {
    return string(1, static_cast<char>('A' + i / KOLOM)) + std::to_string(i % KOLOM + 1);
}

// Menghitung banyaknya kursi yang sudah terisi.
auto hitungTerisi(const bool terisi[], int jumlah) -> int {
    int banyak = 0;
    for (int i = 0; i < jumlah; i++) {
        banyak += terisi[i] ? 1 : 0;
    }
    return banyak;
}

// Mencetak denah: [ ] kursi kosong, [X] kursi terisi, beserta ringkasan terisi dari total.
auto tampilkanDenah(const bool terisi[], int jumlah) -> void {
    cout << "\n        LAYAR\n    ";
    for (int k = 1; k <= KOLOM; k++) {
        cout << " " << k << "  ";
    }
    cout << "\n";
    for (int b = 0; b < BARIS; b++) {
        cout << " " << static_cast<char>('A' + b) << "  ";
        for (int k = 0; k < KOLOM; k++) {
            const int i = b * KOLOM + k;
            if (i < jumlah) {
                cout << (terisi[i] ? "[X] " : "[ ] ");
            }
        }
        cout << "\n";
    }
    cout << "Terisi " << hitungTerisi(terisi, jumlah) << " dari " << jumlah << " kursi.\n";
}

// Satu pemesanan: pilih kursi, tolak bila sudah terisi, lalu catat nama pemesan dan cetak harganya.
auto pesanKursi(const int harga[], string pemesan[], bool terisi[], int jumlah) -> void {
    tampilkanDenah(terisi, jumlah);
    const auto i = bacaKursi("Kursi yang dipesan (0 batal)", jumlah);
    if (i < 0) {
        cout << "Pemesanan dibatalkan.\n";
        return;
    }
    if (terisi[i]) {
        cout << "Kursi " << kodeKursi(i) << " sudah dipesan " << pemesan[i] << ".\n";
        return;
    }
    pemesan[i] = bacaNama("Nama pemesan");
    terisi[i] = true;
    cout << "Kursi " << kodeKursi(i) << " dipesan atas nama " << pemesan[i]
         << ". Harga: " << harga[i] << "\n";
}

// Satu pembatalan: pilih kursi, tolak bila memang belum dipesan, lalu kosongkan dan cetak uang kembali.
auto batalkanPesanan(const int harga[], string pemesan[], bool terisi[], int jumlah) -> void {
    tampilkanDenah(terisi, jumlah);
    const auto i = bacaKursi("Kursi yang dibatalkan (0 batal)", jumlah);
    if (i < 0) {
        cout << "Pembatalan dibatalkan.\n";
        return;
    }
    if (!terisi[i]) {
        cout << "Kursi " << kodeKursi(i) << " belum dipesan.\n";
        return;
    }
    cout << "Pesanan " << pemesan[i] << " untuk kursi " << kodeKursi(i)
         << " dibatalkan. Kembalikan: " << harga[i] << "\n";
    pemesan[i] = "";
    terisi[i] = false;
}

// Mencetak banyaknya kursi terisi dan kosong serta total pendapatan dari kursi terisi.
auto cetakPendapatan(const int harga[], const bool terisi[], int jumlah) -> void {
    int total = 0;
    for (int i = 0; i < jumlah; i++) {
        if (terisi[i]) {
            total += harga[i];
        }
    }
    const int isi = hitungTerisi(terisi, jumlah);
    cout << "\n--- Pendapatan ---\n"
         << "Kursi terisi : " << isi << "\n"
         << "Kursi kosong : " << jumlah - isi << "\n"
         << "Pendapatan   : " << total << "\n";
}
