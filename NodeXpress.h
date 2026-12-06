#ifndef NODEXPRESS_H
#define NODEXPRESS_H

#include <string>
using namespace std;

struct Paket {
    string noResi;
    string penerima;
    string alamat;
    float berat;
    string status;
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

#endif