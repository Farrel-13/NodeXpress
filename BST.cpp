
#include "NodeXpress.h"
#include <iostream>

using namespace std;

NodeBST* rootBST = nullptr;

// Menambahkan paket ke dalam BST
void insertBST(Paket* paket) {
    NodeBST* baru = new NodeBST{
        paket, nullptr, nullptr
    };

    if (rootBST == nullptr) {
        rootBST = baru;
        return;
    }

    NodeBST* bantu = rootBST;

    while (true) {
        if (paket->noResi < bantu->data->noResi) {
            if (bantu->left == nullptr) {
                bantu->left = baru;
                return;
            }
            bantu = bantu->left;
        }
        else {
            if (bantu->right == nullptr) {
                bantu->right = baru;
                return;
            }
            bantu = bantu->right;
        }
    }
}

// Mencari paket berdasarkan nomor resi
Paket* searchBST(const string& resi) {
    NodeBST* bantu = rootBST;

    while (bantu != nullptr) {
        if (resi == bantu->data->noResi) {
            return bantu->data;
        }
        else if (resi < bantu->data->noResi) {
            bantu = bantu->left;
        }
        else {
            bantu = bantu->right;
        }
    }

    return nullptr;
}

//Menghapus node BST secara rekursif (hanya node, bukan data Paket-nya)
static NodeBST* hapusNodeBST(NodeBST* node, const string& resi) {
    if (node == nullptr) {
        return nullptr;
    }

    if (resi < node->data->noResi) {
        node->left = hapusNodeBST(node->left, resi);
    }
    else if (resi > node->data->noResi) {
        node->right = hapusNodeBST(node->right, resi);
    }
    else {
        // Kasus 1 & 2: tidak punya anak kiri atau tidak punya anak kanan
        if (node->left == nullptr) {
            NodeBST* kanan = node->right;
            delete node;
            return kanan;
        }
        if (node->right == nullptr) {
            NodeBST* kiri = node->left;
            delete node;
            return kiri;
        }

        // Kasus 3: punya dua anak -> ganti dengan successor (terkecil di subtree kanan)
        NodeBST* successor = node->right;
        while (successor->left != nullptr) {
            successor = successor->left;
        }

        node->data = successor->data;
        node->right = hapusNodeBST(node->right, successor->data->noResi);
    }

    return node;
}

// Menghapus paket dari BST berdasarkan nomor resi
void deleteBST(const string& resi) {
    rootBST = hapusNodeBST(rootBST, resi);
}

// Membebaskan seluruh node BST (data Paket dibebaskan oleh bersihkanMemori)
static void hapusSemuaNodeBST(NodeBST* node) {
    if (node == nullptr) {
        return;
    }

    hapusSemuaNodeBST(node->left);
    hapusSemuaNodeBST(node->right);
    delete node;
}

void bersihkanBST() {
    hapusSemuaNodeBST(rootBST);
    rootBST = nullptr;
}