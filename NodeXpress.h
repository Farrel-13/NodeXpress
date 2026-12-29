#ifndef NODEXPRESS_H
#define NODEXPRESS_H

#include <string>
using namespace std;

struct Paket {
    string noResi;
    string penerima;
    string alamat;
    char zona;      // 'A' - 'F', ditentukan dari pulau pada alamat tujuan
    float berat;
    string status;
    int ongkir;     // 0 = belum dihitung/disimpan
    Paket* next;
};

struct Kurir {
    string idKurir;
    string namaKurir;
    Kurir* next;
    Paket* headPaket;
};

struct NodeBST {
    Paket* data;
    NodeBST* left;
    NodeBST* right;
};

extern Kurir* headKurir;
extern NodeBST* rootBST;

// Input
void bersihkanInput();
int inputAngka(const string& pesan, int minimum, int maksimum);
float inputBerat();
string inputTeks(const string& pesan);

// Kurir
void kurir(const string& id, const string& nama);
Kurir* cariKurir(const string& id);
void tampilkanKurir();

// Paket
void tambahPaket();
void lihatPaket();
void bersihkanMemori();
void cariPaket();
void updateStatus();
void hapusPaket();

// BST
void insertBST(Paket* paket);
Paket* searchBST(const string& resi);
void deleteBST(const string& resi);
void bersihkanBST();

// Ongkir
bool bacaZonaDariAlamat(const string& alamat, char& zona);
string namaZona(char zona);
string teksZona(char zona);
int tarifZona(char zona);
int hitungBiaya(float berat, char zona);
string formatRupiah(int nilai);
string teksOngkir(int ongkir);
void hitungOngkir();

#endif