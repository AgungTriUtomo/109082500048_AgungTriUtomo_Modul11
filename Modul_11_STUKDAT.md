# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Agung Tri Utomo - 109082500048</p>

## Dasar Teori

Linked list adalah struktur data yang elemennya dihubungkan dengan pointer, jadi menambah atau menghapus elemen tidak perlu menggeser elemen lain seperti pada array [2]. Pada modul ini dipelajari multi linked list dan circular linked list.

### A. Multi Linked List<br/>
Multi linked list adalah kumpulan list yang saling berhubungan. Setiap elemen bisa punya list sendiri, sehingga ada list induk dan list anak [4]. Simpul induk menyimpan data, pointer ke induk berikutnya, dan pointer ke awal list anaknya [1].

#### 1. Insert
Untuk menambah anak, induknya dicari dulu, lalu anak dimasukkan ke list anak milik induk itu. Menambah induk sama seperti insert pada singly, doubly, dan circular linked list [4].
#### 2. Delete
Menghapus anak juga harus tahu induknya dulu. Kalau induk dihapus, semua anaknya ikut dihapus [4].

### B. Doubly Linked List<br/>
Setiap simpul punya pointer next dan prev, jadi list bisa ditelusuri maju dan mundur dan penghapusan elemen lebih mudah [3].

### C. Circular Linked List<br/>
Pada circular linked list, elemen terakhir menunjuk kembali ke elemen pertama sehingga tidak ada NULL di ujung list. Penelusuran berhenti saat pointer kembali ke First.

## Guided

### 1. Deklarasi ADT Multi Linked List Menu Restoran (mll.h)

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```
Penjelasan singkat guided 1

File mll.h berisi struktur data menu restoran. Induknya adalah kategori makanan dan anaknya adalah menu makanan. Setiap nodeParent punya data kategori, pointer next dan prev, dan L_Anak sebagai list anaknya. List induk dan list anak sama-sama doubly linked list dengan first dan last. Di bawahnya ada prototipe fungsi untuk create list, alokasi, insert, delete, find, update, print, dan hapus list.

### 2. Implementasi Fungsi (mll.cpp)

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```
Penjelasan singkat guided 2

File mll.cpp berisi isi dari semua fungsi di mll.h. Fungsi alokasi membuat node baru dengan new, sedangkan dealokasi menghapusnya dengan delete. Fungsi insertFirst, insertLast, dan insertAfter memasang node baru di awal, di akhir, atau setelah node tertentu. Fungsi delete melepas node dari list, dan kalau yang dihapus parent maka anak-anaknya dihapus dulu dengan hapusListAnak. Fungsi find dan update menelusuri list sampai ID yang dicari ketemu. Untuk child, penelusurannya memakai dua perulangan karena child ada di dalam parent. Fungsi print menampilkan isi list, dan hapusListInduk menghapus semua parent beserta child-nya.

### 3. Program Utama (main.cpp)

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```
Penjelasan singkat guided 3

Di main, list induk dibuat lalu diisi tiga kategori: Makanan Berat, Minuman, dan Dessert. Setelah itu menu dimasukkan ke tiap kategori. Pada kategori Minuman, Jus Alpukat dimasukkan di awal sehingga tampil sebelum Es Teh Manis. Berikutnya dicoba pencarian (K02 dan M01 ketemu, X99 tidak ketemu), update (Dessert menjadi Makanan Penutup dan Nasi Goreng Spesial menjadi Nasgor Gila harga 28000), dan delete (Jus Alpukat serta kategori terakhir dihapus). Di tampilan akhir tersisa kategori Makanan Berat dan Minuman.

### Output Guided :

##### Output 1
![Screenshot Output Guided 1](https://github.com/AgungTriUtomo/109082500048_Agung-Tri-Utomo/blob/main/Pertemuan13_Modul13/Output-Guided1.png)

##### Output 2
![Screenshot Output Guided 2](https://github.com/AgungTriUtomo/109082500048_Agung-Tri-Utomo/blob/main/Pertemuan13_Modul13/Output-Guided2.png)

## Unguided

### 1. Perhatikan program multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut.

**multilist.h**

```C++
/* file : multilist.h */
/* ADT list berkait (multi linked list) dengan representasi fisik pointer */
/* info tipe adalah integer */
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <cstddef>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

/* list kosong jika L.first = Nil
   setiap elemen address P dapat diacu P->info atau P->next */

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

/********* pengecekan apakah list kosong ***********/
boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

/********* pembuatan list kosong *********/
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

/********* manajemen memori *********/
address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeanak X, address_anak P);

/********* penambahan elemen **********/
void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

/********* penghapusan sebuah elemen *********/
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

/********* proses semua elemen list *********/
void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

/********* proses terhadap list **********/
void delAllAnak(listanak &L);   /* tambahan: hapus semua anak pada satu induk */
void delAll(listinduk &L);

#endif
```

**multilist.cpp**

```C++
#include "multilist.h"

/********* pengecekan apakah list kosong ***********/
boolean ListEmpty(listinduk L) {
    return (L.first == Nil);
}

boolean ListEmptyAnak(listanak L) {
    return (L.first == Nil);
}

/********* pembuatan list kosong *********/
void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

/********* manajemen memori *********/
address alokasi(infotypeinduk P) {
    address Q = new (nothrow) elemen_list_induk;
    if (Q != Nil) {
        Q->info = P;
        CreateListAnak(Q->lanak);
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new (nothrow) elemen_list_anak;
    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || !fFindElm(L, P) || P == L.first) {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeanak X, address_anak P) {
    if (P == Nil || P->info != X || !fFindElmanak(Lanak, P) || P == Lanak.first) {
        return Nil;
    }
    return P->prev;
}

/********* penambahan elemen **********/
void insertFirst(listinduk &L, address P) {
    P->prev = Nil;
    P->next = L.first;
    if (ListEmpty(L)) {
        L.last = P;
    } else {
        L.first->prev = P;
    }
    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec) {
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }
    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L)) {
        insertFirst(L, P);
    } else {
        insertAfter(L, P, L.last);
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    P->prev = Nil;
    P->next = L.first;
    if (ListEmptyAnak(L)) {
        L.last = P;
    } else {
        L.first->prev = P;
    }
    L.first = P;
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }
    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        insertFirstAnak(L, P);
    } else {
        insertAfterAnak(L, P, L.last);
    }
}

/********* penghapusan sebuah elemen *********/
/* Catatan: saat induk dihapus, seluruh anaknya ikut dihapus */
void delFirst(listinduk &L, address &P) {
    P = L.first;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
    delAllAnak(P->lanak);
}

void delLast(listinduk &L, address &P) {
    P = L.last;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
    delAllAnak(P->lanak);
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Prec->next;
    if (P == Nil) return;
    Prec->next = P->next;
    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
    delAllAnak(P->lanak);
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    address Q = Nil;
    if (P == Nil) return;
    if (P == L.first) {
        delFirst(L, Q);
    } else if (P == L.last) {
        delLast(L, Q);
    } else {
        delAfter(L, Q, P->prev);
    }
    dealokasi(Q);
}

void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;
    if (P == Nil) return;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Prec->next;
    if (P == Nil) return;
    Prec->next = P->next;
    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    address_anak Q = Nil;
    if (P == Nil) return;
    if (P == L.first) {
        delFirstAnak(L, Q);
    } else if (P == L.last) {
        delLastAnak(L, Q);
    } else {
        delAfterAnak(L, Q, P->prev);
    }
    dealokasiAnak(Q);
}

/********* proses semua elemen list *********/
void printInfo(listinduk L) {
    address P = L.first;
    if (P == Nil) {
        cout << "(list induk kosong)" << endl;
        return;
    }
    while (P != Nil) {
        cout << "Induk : " << P->info << endl;
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listinduk L) {
    int n = 0;
    address P = L.first;
    while (P != Nil) {
        n++;
        P = P->next;
    }
    return n;
}

void printInfoAnak(listanak Lanak) {
    address_anak P = Lanak.first;
    if (P == Nil) {
        cout << "    (tidak punya anak)" << endl;
        return;
    }
    while (P != Nil) {
        cout << "    Anak : " << P->info << endl;
        P = P->next;
    }
}

int nbListAnak(listanak Lanak) {
    int n = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        n++;
        P = P->next;
    }
    return n;
}

/********* proses terhadap list **********/
void delAllAnak(listanak &L) {
    address_anak P;
    while (!ListEmptyAnak(L)) {
        delFirstAnak(L, P);
        dealokasiAnak(P);
    }
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}
```

**main.cpp**

```C++
#include "multilist.h"

int main() {
    listinduk L;
    address P1, P2, P3, Q;
    address_anak A, B;

    CreateList(L);

    cout << "=== 1. Insert induk (insertLast) ===" << endl;
    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== 2. Insert anak pada induk 1 dan induk 3 ===" << endl;
    P1 = findElm(L, 1);
    insertLastAnak(P1->lanak, alokasiAnak(11));
    insertLastAnak(P1->lanak, alokasiAnak(12));
    insertLastAnak(P1->lanak, alokasiAnak(13));
    P3 = findElm(L, 3);
    insertLastAnak(P3->lanak, alokasiAnak(31));
    insertLastAnak(P3->lanak, alokasiAnak(32));
    printInfo(L);
    cout << endl;

    cout << "=== 3. insertFirstAnak dan insertAfterAnak pada induk 1 ===" << endl;
    insertFirstAnak(P1->lanak, alokasiAnak(10));
    A = findElm(P1->lanak, 11);
    insertAfterAnak(P1->lanak, alokasiAnak(111), A);
    printInfoAnak(P1->lanak);
    cout << "Jumlah anak induk 1 : " << nbListAnak(P1->lanak) << endl << endl;

    cout << "=== 4. Pencarian ===" << endl;
    P2 = findElm(L, 2);
    cout << "Induk 2 " << (P2 != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    cout << "Induk 9 " << (findElm(L, 9) != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    A = findElm(P1->lanak, 12);
    cout << "Anak 12 di induk 1 " << (A != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    B = findBeforeAnak(P1->lanak, 12, A);
    if (B != Nil) cout << "Elemen sebelum anak 12 : " << B->info << endl;
    Q = findBefore(L, P3);
    if (Q != Nil) cout << "Induk sebelum induk 3 : " << Q->info << endl;
    cout << endl;

    cout << "=== 5. Delete anak pada induk 1 ===" << endl;
    delLastAnak(P1->lanak, B);
    cout << "delLastAnak -> " << B->info << " dihapus" << endl;
    dealokasiAnak(B);
    delFirstAnak(P1->lanak, B);
    cout << "delFirstAnak -> " << B->info << " dihapus" << endl;
    dealokasiAnak(B);
    delPAnak(P1->lanak, 12);
    cout << "delPAnak(12) -> anak 12 dihapus" << endl;
    printInfo(L);
    cout << endl;

    cout << "=== 6. Delete induk 1 (anaknya ikut terhapus) ===" << endl;
    delP(L, 1);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== 7. insertFirst dan delLast induk ===" << endl;
    insertFirst(L, alokasi(0));
    delLast(L, Q);
    cout << "delLast -> induk " << Q->info << " dihapus beserta anak-anaknya" << endl;
    dealokasi(Q);
    printInfo(L);
    cout << endl;

    cout << "=== 8. delAll ===" << endl;
    delAll(L);
    printInfo(L);
    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1](https://github.com/AgungTriUtomo/109082500048_AgungTriUtomo_Modul11/blob/main/Output/Output%20Unguided%201.png)

Penjelasan unguided 1

Program dibuat dalam tiga file, yaitu multilist.h, multilist.cpp, dan main.cpp. List induk dan list anak sama-sama doubly linked list, dan setiap induk menyimpan list anaknya di field lanak.

Ada beberapa perubahan dari multilist.h di modul supaya bisa dikompilasi: menambah typedef bool boolean, mengganti tipe list pada printInfo dan nbList menjadi listinduk, dan menambah prosedur delAllAnak untuk menghapus semua anak dari satu induk.

Di multilist.cpp, fungsi alokasi membuat elemen dengan new, findElm menelusuri list sampai info yang dicari ketemu, dan fungsi insert mengatur pointer next dan prev. Untuk menambah anak, induknya dicari dulu dengan findElm. Pada fungsi delete induk, semua anaknya dihapus dulu dengan delAllAnak, dan delAll menghapus seluruh list.

Pada Output 1, tiga induk (1, 2, 3) dibuat, lalu induk 1 diberi anak 11, 12, 13 dan induk 3 diberi anak 31 dan 32. Anak 10 dan 111 ditambahkan dengan insertFirstAnak dan insertAfterAnak. Pencarian induk 2 dan anak 12 berhasil, sedangkan induk 9 tidak ditemukan.

Pada Output 2, anak 13, 10, dan 12 dihapus dari induk 1. Lalu induk 1 dihapus beserta anaknya, induk 0 ditambahkan, dan induk 3 dihapus dengan delLast. Terakhir delAll mengosongkan list.

### 2. Buatlah ADT Multi Linked list pada file "circularlist.h" (ADT mahasiswa), implementasikan pada "circularlist.cpp", dan coba pada "main.cpp".

**circularlist.h**

```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);

void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);

void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);

address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

**circularlist.cpp**

```C++
#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new (nothrow) ElmList;
    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        P->next = P;
        L.First = P;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        insertFirst(L, P);
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        P = L.First;
        L.First = P->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Prec->next;
    if (P == L.First) {
        deleteFirst(L, P);
    } else {
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else if (L.First->next == L.First) {
        deleteFirst(L, P);
    } else {
        address Q = L.First;
        while (Q->next->next != L.First) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong" << endl;
        return;
    }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.First);
}
```

**main.cpp**

```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    /**
    * PR : mengalokasikan sebuah elemen list dengan info sesuai input
    * FS : address P menunjuk elemen dengan info sesuai input
    */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);

    /* ---------- pengujian tambahan: findElm dan delete ---------- */
    cout << "=== pengujian tambahan ===" << endl;
    x.nim = "99";
    cout << "findElm NIM 99 : " << (findElm(L, x) == Nil ? "NIL (tidak ditemukan)" : "ditemukan") << endl;

    deleteFirst(L, P1);
    cout << "deleteFirst -> " << P1->info.nama << " dihapus" << endl;
    dealokasi(P1);

    deleteLast(L, P1);
    cout << "deleteLast  -> " << P1->info.nama << " dihapus" << endl;
    dealokasi(P1);

    x.nim = "04";
    P1 = findElm(L, x);
    deleteAfter(L, P1, P2);
    cout << "deleteAfter (setelah " << P1->info.nama << ") -> " << P2->info.nama << " dihapus" << endl;
    dealokasi(P2);

    cout << endl;
    printInfo(L);
    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2](https://github.com/AgungTriUtomo/109082500048_AgungTriUtomo_Modul11/blob/main/Output/Output%20Unguided%202.png)

Penjelasan unguided 2

ADT ini berupa circular linked list satu arah dengan tipe infotype mahasiswa (nama, nim, jenis_kelamin, ipk). Prosedur pembuat list saya tulis createList supaya sama dengan yang dipanggil di main.cpp soal.

Pada insertFirst dan insertLast, elemen terakhir dicari dulu supaya next-nya tetap menunjuk ke First. Prosedur delete mengecek kasus list kosong dan list satu elemen. Fungsi findElm mencari berdasarkan nim dengan do...while yang berhenti saat kembali ke First, dan printInfo menelusuri list dengan cara yang sama.

Output 1 adalah hasil main.cpp dari soal, dengan urutan Ali, Bobi, Hilmi, Danu, Eli, Fahmi, Gita, Cindi. Urutan ini berbeda dari Gambar 13-11 karena di kode soal Cindi disisipkan setelah NIM 07 dan Hilmi setelah NIM 02. Kalau keduanya ditukar, hasilnya sama dengan gambar di modul.

Output 2 adalah tambahan untuk mencoba delete. deleteFirst menghapus Ali, deleteLast menghapus Cindi, dan deleteAfter setelah Danu menghapus Eli. Data yang tersisa adalah Bobi, Hilmi, Danu, Fahmi, dan Gita.

## Kesimpulan

Multi linked list dipakai untuk data yang punya hubungan induk dan anak, di mana setiap induk punya list anak sendiri. Kalau induk dihapus, anaknya juga harus dihapus supaya memori tidak terbuang. Pada circular linked list, elemen terakhir selalu menunjuk ke First sehingga penelusuran berhenti saat kembali ke elemen awal.

## Referensi
[1] Stojisavljević, Đ., Brtka, E., Brtka, V., & Berković, I. (2015). "Multi linked lists: an object-oriented approach". ICIST 2015 - 5th International Conference on Information Society and Technology, hlm. 391-396. Diakses pada 12 Desember 2026 melalui https://www.eventiotic.com/eventiotic/files/Papers/URL/icist2015_71.pdf
<br>[2] Fitra, M. R. A., Effendi, A. A. S., & Ramadhani, F. (2025). "Implementasi Python dalam Pengolahan Data Pribadi Mahasiswa Ilmu Komputer Angkatan 23 pada Universitas Negeri Medan Menggunakan Struktur Data Linked List". JATI (Jurnal Mahasiswa Teknik Informatika), 9(1), 51-58. Diakses pada 12 Desember 2026 melalui https://ejournal.itn.ac.id/jati/article/download/12164/6831
<br>[3] Saketang, T. R. Y., Pandiangan, G. R., Matondang, F. A., & Situmorang, R. I. (2025). "Implementasi Struktur Data Stack pada Sistem Recently Played Music Streaming Berbasis Prinsip LIFO". JPIM: Jurnal Penelitian Ilmiah Multidisipliner, 2(3), 1192-1197. Diakses pada 12 Desember 2026 melalui https://ojs.ruangpublikasi.com/index.php/jpim/article/download/1011/842/3224
<br>[4] Telkom University. (n.d.). "Modul 13 Multi Linked List". Praktikum Struktur Data. Fakultas Informatika.
