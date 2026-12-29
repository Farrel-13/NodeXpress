#include "NodeXpress.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

// Fungsi untuk menghasilkan nomor resi unik
string generateNoResi() {
    static int nomorBerikutnya = 1;
    stringstream resi;
    resi << "NXP" << setw(4) << setfill('0') << nomorBerikutnya++;
    return resi.str();
}

// Fungsi untuk menambahkan paket baru ke kurir yang dipilih
void tambahPaket() {
    tampilkanKurir();

    string id = inputTeks("\nPilih ID kurir: ");
    Kurir* kurir = cariKurir(id);

    if (kurir == nullptr) {
        cout << "ID kurir tidak ditemukan.\n";
        return;
    }

    string resi = generateNoResi();
    cout << "Nomor resi: " << resi << '\n';

    string penerima = inputTeks("Nama penerima: ");
    cout << "\nFormat alamat: Kota, Provinsi, Pulau\n";
    cout << "Contoh       : Purwokerto, Jawa Tengah, Jawa\n";
    cout << "Pulau        : Sumatra, Jawa, Bali & Nusa Tenggara,\n";
    cout << "               Kalimantan, Sulawesi, Maluku & Papua\n";

    string alamat;
    char zona;

    while (true) {
        alamat = inputTeks("Alamat tujuan: ");

        if (bacaZonaDariAlamat(alamat, zona)) {
            break;
        }

        cout << "Alamat tidak valid. Pastikan formatnya Kota, Provinsi, Pulau "
             << "dan pulau sesuai daftar.\n";
    }

    cout << "Zona tujuan  : " << teksZona(zona) << '\n';
    float berat = inputBerat();

    Paket* baru = new Paket{
        resi, penerima, alamat, zona, berat,
        "Diproses", 0, nullptr
    };
    if (kurir->headPaket == nullptr) {
        kurir->headPaket = baru;
    } else {
        Paket* bantu = kurir->headPaket;

        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }

        bantu->next = baru;
    }
    insertBST(baru);

    cout << "Paket berhasil ditambahkan ke kurir "
         << kurir->namaKurir << ".\n";
}

// Fungsi untuk menampilkan semua paket yang terdaftar
void lihatPaket() {
    Kurir* kurir = headKurir;
    bool adaPaket = false;

    while (kurir != nullptr) {
        if (kurir->headPaket != nullptr) {
            adaPaket = true;
            cout << "\n========================================\n";
            cout << "ID Kurir   : " << kurir->idKurir << '\n';
            cout << "Nama Kurir : " << kurir->namaKurir << '\n';

            Paket* paket = kurir->headPaket;
            while (paket != nullptr) {
                cout << "Nomor Resi : " << paket->noResi
                        << "\nPenerima   : " << paket->penerima
                        << "\nAlamat     : " << paket->alamat
                        << "\nBerat      : " << paket->berat << " kg"
                        << "\nStatus     : " << paket->status
                        << "\nZona       : " << teksZona(paket->zona)
                        << "\nOngkir     : " << teksOngkir(paket->ongkir) << '\n';
                paket = paket->next;
            }
        }
        kurir = kurir->next;
    }

    if (!adaPaket) {
        cout << "Belum ada paket yang terdaftar.\n";
    }

    cout << "\nTekan Enter untuk kembali ke menu...";
    cin.get();
}

// Fungsi untuk membersihkan memori yang dialokasikan untuk kurir dan paket
void bersihkanMemori() {
    Kurir* kurir = headKurir;

    while (kurir != nullptr) {
        Kurir* kurirBerikutnya = kurir->next;
        Paket* paket = kurir->headPaket;

        while (paket != nullptr) {
            Paket* paketBerikutnya = paket->next;
            delete paket;
            paket = paketBerikutnya;
        }

        delete kurir;
        kurir = kurirBerikutnya;
    }

    headKurir = nullptr;
    bersihkanBST();
}


void cariPaket() {
    string resi = inputTeks("\nMasukkan nomor resi: ");

    Paket* paket = searchBST(resi);

    if (paket == nullptr) {
        cout << "\nPaket dengan nomor resi "
             << resi << " tidak ditemukan.\n";
        return;
    }

    Kurir* kurir = headKurir;

    while (kurir != nullptr) {
        Paket* bantu = kurir->headPaket;

        while (bantu != nullptr) {
            if (bantu == paket) {
                cout << "\n===== DETAIL PAKET =====\n";
                cout << "ID Kurir   : " << kurir->idKurir << '\n';
                cout << "Nama Kurir : " << kurir->namaKurir << '\n';
                cout << "Nomor Resi : " << paket->noResi << '\n';
                cout << "Penerima   : " << paket->penerima << '\n';
                cout << "Alamat     : " << paket->alamat << '\n';
                cout << "Berat      : " << paket->berat << " kg\n";
                cout << "Status     : " << paket->status << '\n';
                cout << "Zona       : " << teksZona(paket->zona) << '\n';
                cout << "Ongkir     : " << teksOngkir(paket->ongkir) << '\n';
                return;
            }

            bantu = bantu->next;
        }

        kurir = kurir->next;
    }
}

void updateStatus() {
    string resi = inputTeks("\nMasukkan nomor resi: ");

    Paket* paket = searchBST(resi);

    if (paket == nullptr) {
        cout << "\nPaket tidak ditemukan.\n";
        return;
    }

    cout << "\n===== UPDATE STATUS =====\n";
    cout << "Nomor Resi    : " << paket->noResi << '\n';
    cout << "Status Lama   : " << paket->status << '\n';

    cout << "\nPilih status baru:\n";
    cout << "1. Diproses\n";
    cout << "2. Dalam Pengiriman\n";
    cout << "3. Terkirim\n";

    int pilihan = inputAngka("Pilihan: ", 1, 3);

    switch (pilihan) {
        case 1:
            paket->status = "Diproses";
            break;

        case 2:
            paket->status = "Dalam Pengiriman";
            break;

        case 3:
            paket->status = "Terkirim";
            break;
    }

    cout << "\nStatus paket berhasil diperbarui!\n";
    cout << "Status Baru   : " << paket->status << '\n';
}

// Fungsi untuk menghapus paket berdasarkan nomor resi
void hapusPaket() {
    string resi = inputTeks("\nMasukkan nomor resi yang akan dihapus: ");

    Paket* paket = searchBST(resi);

    if (paket == nullptr) {
        cout << "\nPaket dengan nomor resi "
             << resi << " tidak ditemukan.\n";
        return;
    }

    cout << "\n===== DETAIL PAKET =====\n";
    cout << "Nomor Resi : " << paket->noResi << '\n';
    cout << "Penerima   : " << paket->penerima << '\n';
    cout << "Alamat     : " << paket->alamat << '\n';
    cout << "Berat      : " << paket->berat << " kg\n";
    cout << "Status     : " << paket->status << '\n';
    cout << "Zona       : " << teksZona(paket->zona) << '\n';
    cout << "Ongkir     : " << teksOngkir(paket->ongkir) << '\n';

    cout << "\nYakin ingin menghapus paket ini?\n";
    cout << "1. Ya, hapus\n";
    cout << "2. Batal\n";

    if (inputAngka("Pilihan: ", 1, 2) == 2) {
        cout << "\nPenghapusan dibatalkan.\n";
        return;
    }

    // Lepas paket dari linked list milik kurir
    Kurir* kurir = headKurir;
    bool terhapusDariKurir = false;

    while (kurir != nullptr && !terhapusDariKurir) {
        Paket* sebelum = nullptr;
        Paket* bantu = kurir->headPaket;

        while (bantu != nullptr && bantu != paket) {
            sebelum = bantu;
            bantu = bantu->next;
        }

        if (bantu != nullptr) {
            if (sebelum == nullptr) {
                kurir->headPaket = bantu->next;
            } else {
                sebelum->next = bantu->next;
            }
            terhapusDariKurir = true;
        } else {
            kurir = kurir->next;
        }
    }

    // Hapus dari BST dulu, baru bebaskan memori paket
    deleteBST(resi);
    delete paket;

    cout << "\nPaket " << resi << " berhasil dihapus.\n";
}