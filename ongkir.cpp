#include "NodeXpress.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

// Data zona: kode, nama pulau, dan tarif dasar per kg (dalam rupiah)
struct InfoZona {
    char kode;
    const char* nama;
    int tarifPerKg;
};

static const InfoZona DAFTAR_ZONA[] = {
    {'A', "Sumatra",              18000},
    {'B', "Jawa",                 10000},
    {'C', "Bali & Nusa Tenggara", 15000},
    {'D', "Kalimantan",           25000},
    {'E', "Sulawesi",             30000},
    {'F', "Maluku & Papua",       45000}
};
static const int JUMLAH_ZONA = 6;

// Penulisan pulau yang dikenali program (huruf kecil) beserta zonanya
struct PetaPulau {
    const char* kunci;
    char zona;
};

static const PetaPulau DAFTAR_PULAU[] = {
    {"sumatra", 'A'}, {"sumatera", 'A'},
    {"jawa", 'B'},
    {"bali", 'C'}, {"nusa tenggara", 'C'}, {"bali & nusa tenggara", 'C'},
    {"bali dan nusa tenggara", 'C'}, {"bali nusa tenggara", 'C'},
    {"kalimantan", 'D'},
    {"sulawesi", 'E'},
    {"maluku", 'F'}, {"papua", 'F'}, {"maluku & papua", 'F'},
    {"maluku dan papua", 'F'}, {"maluku papua", 'F'}
};
static const int JUMLAH_PULAU = 15;

// Menghapus spasi di awal dan akhir teks
static string trim(const string& teks) {
    size_t awal = teks.find_first_not_of(" \t");
    if (awal == string::npos) {
        return "";
    }
    size_t akhir = teks.find_last_not_of(" \t");
    return teks.substr(awal, akhir - awal + 1);
}

// Mengubah teks menjadi huruf kecil
static string hurufKecil(string teks) {
    transform(teks.begin(), teks.end(), teks.begin(),
              [](unsigned char c) { return tolower(c); });
    return teks;
}

// Membaca zona dari alamat berformat "..., Provinsi, Pulau"
// Bagian terakhir dianggap pulau, bagian sebelumnya provinsi.
// Alamat minimal terdiri dari 3 bagian: Kota, Provinsi, Pulau.
bool bacaZonaDariAlamat(const string& alamat, char& zona) {
    vector<string> bagian;
    stringstream ss(alamat);
    string item;

    while (getline(ss, item, ',')) {
        bagian.push_back(trim(item));
    }

    if (bagian.size() < 3) {
        return false;
    }

    for (size_t i = 0; i < bagian.size(); i++) {
        if (bagian[i].empty()) {
            return false;
        }
    }

    string pulau = hurufKecil(bagian.back());

    for (int i = 0; i < JUMLAH_PULAU; i++) {
        if (pulau == DAFTAR_PULAU[i].kunci) {
            zona = DAFTAR_PULAU[i].zona;
            return true;
        }
    }

    return false;
}

// Mengambil data zona berdasarkan kode (nullptr jika tidak ada)
static const InfoZona* cariZona(char kode) {
    for (int i = 0; i < JUMLAH_ZONA; i++) {
        if (DAFTAR_ZONA[i].kode == kode) {
            return &DAFTAR_ZONA[i];
        }
    }
    return nullptr;
}

string namaZona(char zona) {
    const InfoZona* info = cariZona(zona);
    return info ? info->nama : "-";
}

string teksZona(char zona) {
    return string(1, zona) + " (" + namaZona(zona) + ")";
}

int tarifZona(char zona) {
    const InfoZona* info = cariZona(zona);
    return info ? info->tarifPerKg : 0;
}

// Ongkir = tarif per kg di zona tujuan x berat (kg, dibulatkan ke atas)
int hitungBiaya(float berat, char zona) {
    int beratBulat = static_cast<int>(ceil(berat));
    return beratBulat * tarifZona(zona);
}

// Mengubah angka menjadi format rupiah, contoh: 1500000 -> "Rp 1.500.000"
string formatRupiah(int nilai) {
    string angka = to_string(nilai);
    string hasil;
    int hitung = 0;

    for (int i = static_cast<int>(angka.size()) - 1; i >= 0; i--) {
        hasil.insert(hasil.begin(), angka[i]);
        hitung++;
        if (hitung % 3 == 0 && i > 0) {
            hasil.insert(hasil.begin(), '.');
        }
    }

    return "Rp " + hasil;
}

// Teks ongkir untuk ditampilkan pada detail paket
string teksOngkir(int ongkir) {
    if (ongkir <= 0) {
        return "Belum dihitung";
    }
    return formatRupiah(ongkir);
}

// Menghitung ongkir paket berdasarkan nomor resi,
// lalu dapat disimpan ke data paket
void hitungOngkir() {
    cout << "\n===== HITUNG ONGKIR =====\n";
    string resi = inputTeks("\nMasukkan nomor resi: ");

    Paket* paket = searchBST(resi);

    if (paket == nullptr) {
        cout << "\nPaket dengan nomor resi "
             << resi << " tidak ditemukan.\n";
        return;
    }

    int beratBulat = static_cast<int>(ceil(paket->berat));
    int total = hitungBiaya(paket->berat, paket->zona);

    cout << "\n===== RINCIAN ONGKIR =====\n";
    cout << "Nomor Resi   : " << paket->noResi << '\n';
    cout << "Penerima     : " << paket->penerima << '\n';
    cout << "Alamat       : " << paket->alamat << '\n';
    cout << "Zona Tujuan  : " << teksZona(paket->zona) << '\n';
    cout << "Tarif Zona   : " << formatRupiah(tarifZona(paket->zona)) << "/kg\n";
    cout << "Berat        : " << paket->berat << " kg (dibulatkan "
         << beratBulat << " kg)\n";
    cout << "Total Ongkir : " << formatRupiah(total) << '\n';

    if (paket->ongkir == total) {
        cout << "\nOngkir ini sudah tersimpan pada data paket.\n";
        return;
    }

    cout << "\nSimpan ongkir ke data paket?\n";
    cout << "1. Ya, simpan\n";
    cout << "2. Tidak\n";

    if (inputAngka("Pilihan: ", 1, 2) == 1) {
        paket->ongkir = total;
        cout << "\nOngkir berhasil disimpan pada paket " << paket->noResi << ".\n";
    } else {
        cout << "\nOngkir tidak disimpan.\n";
    }
}