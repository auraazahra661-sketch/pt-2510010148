// kas.cpp: Kas Organisasi Mahasiswa. Tugas Besar Pemrograman Terstruktur.
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS = 100;                 // daya tampung larik
const string BERKAS = "kas.txt";
const int MASUK = 1;
const int KELUAR = 2;

struct Transaksi {
    int hari;
    int bulan;
    int tahun;
    int jenis;                        // 1 = masuk, 2 = keluar
    int jumlah;                       // rupiah
    string keterangan;
};

// Pembantu
int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);
int hariMaksimum(int bulan, int tahun);
long long hitungTotal(const Transaksi daftar[], int jumlah, int jenis);
void cetakBaris(const Transaksi& t, int nomor);
string hurufKecil(string teks);

// Menu
void catatTransaksi(Transaksi daftar[], int& jumlah);
void tampilkanTransaksi(const Transaksi daftar[], int jumlah);
void tampilkanSaldo(const Transaksi daftar[], int jumlah);
void rekapPerJenis(const Transaksi daftar[], int jumlah);
void cariTransaksi(const Transaksi daftar[], int jumlah);

// Berkas
int muatDaftar(Transaksi daftar[], string nama_berkas);
bool simpanDaftar(const Transaksi daftar[], int jumlah, string nama_berkas);

int main() {
    Transaksi daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    cout << "=== Kas Organisasi Mahasiswa ===\n";
    cout << "Data dimuat: " << jumlah << " transaksi.\n";

    int pilihan = 0;
    do {
        cout << "\n1. Catat transaksi\n";
        cout << "2. Daftar transaksi\n";
        cout << "3. Saldo\n";
        cout << "4. Rekap per jenis\n";
        cout << "5. Cari keterangan\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                catatTransaksi(daftar, jumlah);
                break;
            case 2:
                tampilkanTransaksi(daftar, jumlah);
                break;
            case 3:
                tampilkanSaldo(daftar, jumlah);
                break;
            case 4:
                rekapPerJenis(daftar, jumlah);
                break;
            case 5:
                cariTransaksi(daftar, jumlah);
                break;
            case 0:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan " << jumlah << " transaksi ke " << BERKAS
                         << ". Sampai jumpa.\n";
                } else {
                    cout << "Gagal menyimpan ke " << BERKAS << ".\n";
                }
                break;
        }
    } while (pilihan != 0);
    return 0;
}

// Membaca bilangan bulat dalam rentang sampai sah.
int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    // cin.peek() memastikan tidak ada sisa ketikan, misalnya "12abc" atau "1.5"
    while (cin.fail() || cin.peek() != '\n' || nilai < bawah || nilai > atas) {
        if (cin.eof()) {              // masukan ditutup: berhenti, jangan berputar terus
            cout << "\nMasukan berakhir. Program dihentikan.\n";
            exit(1);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas
             << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

// Membaca satu baris teks yang tidak boleh kosong atau berisi spasi saja.
string bacaTeks(string label) {
    string teks;
    cout << label << ": ";
    getline(cin, teks);
    while (teks.find_first_not_of(" \t") == string::npos) {
        if (cin.eof()) {
            cout << "\nMasukan berakhir. Program dihentikan.\n";
            exit(1);
        }
        cout << "Tidak boleh kosong. Coba lagi: ";
        getline(cin, teks);
    }
    return teks;
}

int hariMaksimum(int bulan, int tahun) {
    if (bulan == 2) {
        bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
        return kabisat ? 29 : 28;
    }
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    }
    return 31;
}

// Menjumlahkan semua transaksi dengan jenis tertentu.
long long hitungTotal(const Transaksi daftar[], int jumlah, int jenis) {
    long long total = 0;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].jenis == jenis) {
            total += daftar[i].jumlah;
        }
    }
    return total;
}

void cetakBaris(const Transaksi& t, int nomor) {
    cout << setw(3) << nomor << ". "
         << setfill('0') << setw(2) << t.hari << "-" << setw(2) << t.bulan
         << "-" << t.tahun << setfill(' ')
         << (t.jenis == MASUK ? "  Masuk " : "  Keluar")
         << "  Rp" << setw(10) << t.jumlah << "  " << t.keterangan << "\n";
}

string hurufKecil(string teks) {
    for (char& huruf : teks) {
        huruf = tolower(static_cast<unsigned char>(huruf));
    }
    return teks;
}

void catatTransaksi(Transaksi daftar[], int& jumlah) {
    if (jumlah >= MAKS) {
        cout << "Daftar penuh (" << MAKS << " transaksi).\n";
        return;
    }
    Transaksi baru;
    baru.tahun = bacaBulat("Tahun", 2000, 2100);
    baru.bulan = bacaBulat("Bulan", 1, 12);
    baru.hari = bacaBulat("Tanggal", 1, hariMaksimum(baru.bulan, baru.tahun));
    baru.jenis = bacaBulat("Jenis, 1 = masuk, 2 = keluar", MASUK, KELUAR);
    baru.jumlah = bacaBulat("Jumlah rupiah", 1, 1000000000);

    long long saldo = hitungTotal(daftar, jumlah, MASUK)
                      - hitungTotal(daftar, jumlah, KELUAR);
    if (baru.jenis == KELUAR && baru.jumlah > saldo) {
        cout << "Ditolak: saldo hanya Rp" << saldo << ".\n";
        return;
    }
    baru.keterangan = bacaTeks("Keterangan");
    daftar[jumlah] = baru;
    jumlah++;
    cout << "Transaksi dicatat.\n";
}

void tampilkanTransaksi(const Transaksi daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada transaksi.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        cetakBaris(daftar[i], i + 1);
    }
}

void tampilkanSaldo(const Transaksi daftar[], int jumlah) {
    long long masuk = hitungTotal(daftar, jumlah, MASUK);
    long long keluar = hitungTotal(daftar, jumlah, KELUAR);
    cout << "Total masuk : Rp" << masuk << "\n";
    cout << "Total keluar: Rp" << keluar << "\n";
    cout << "Saldo       : Rp" << masuk - keluar << "\n";
}

void rekapPerJenis(const Transaksi daftar[], int jumlah) {
    int banyakMasuk = 0;
    int banyakKeluar = 0;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].jenis == MASUK) {
            banyakMasuk++;
        } else {
            banyakKeluar++;
        }
    }
    cout << "Masuk : " << banyakMasuk << " transaksi, total Rp"
         << hitungTotal(daftar, jumlah, MASUK) << "\n";
    cout << "Keluar: " << banyakKeluar << " transaksi, total Rp"
         << hitungTotal(daftar, jumlah, KELUAR) << "\n";
}

// Fitur tambahan: cari kata pada keterangan, huruf besar/kecil diabaikan.
void cariTransaksi(const Transaksi daftar[], int jumlah) {
    string dicari = hurufKecil(bacaTeks("Kata yang dicari"));
    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        if (hurufKecil(daftar[i].keterangan).find(dicari) != string::npos) {
            cetakBaris(daftar[i], i + 1);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        cout << "Tidak ditemukan.\n";
    }
}

// Satu baris: hari bulan tahun jenis jumlah keterangan
int muatDaftar(Transaksi daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return 0;                     // berkas belum ada: bukan error
    }
    int jumlah = 0;
    string baris;
    while (jumlah < MAKS && getline(berkas, baris)) {
        istringstream isi(baris);
        Transaksi t;
        isi >> t.hari >> t.bulan >> t.tahun >> t.jenis >> t.jumlah >> ws;
        getline(isi, t.keterangan);
        bool sah = !t.keterangan.empty()
                   && t.tahun >= 2000 && t.tahun <= 2100
                   && t.bulan >= 1 && t.bulan <= 12
                   && t.hari >= 1 && t.hari <= hariMaksimum(t.bulan, t.tahun)
                   && (t.jenis == MASUK || t.jenis == KELUAR)
                   && t.jumlah >= 1 && t.jumlah <= 1000000000;
        if (sah) {
            daftar[jumlah] = t;
            jumlah++;
        } else {
            cout << "Baris rusak dilewati: " << baris << "\n";
        }
    }
    if (jumlah == MAKS && getline(berkas, baris)) {
        cout << "Peringatan: berkas melebihi daya tampung, sisanya tidak dimuat.\n";
    }
    return jumlah;
}

bool simpanDaftar(const Transaksi daftar[], int jumlah, string nama_berkas) {
    ofstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; i++) {
        berkas << daftar[i].hari << " " << daftar[i].bulan << " "
               << daftar[i].tahun << " " << daftar[i].jenis << " "
               << daftar[i].jumlah << " " << daftar[i].keterangan << "\n";
    }
    return berkas.good();
}
