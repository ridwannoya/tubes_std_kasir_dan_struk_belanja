#ifndef KASIR_H_INCLUDED
#define KASIR_H_INCLUDED

#include <string>
#include <cstddef>
#include <iostream>
using namespace std;

#define Nil NULL

const int PPN_PERSEN = 11;
const string NAMA_TOKO = "TOKO SEJAHTERA";

struct item {
    string kode;
    string nama;
    long long harga;
    int jumlah;
};

typedef item infotype;
typedef struct elmlist *address;

struct elmlist {
    infotype info;
    address next;
};

struct list {
    address first;
};

struct infoStruk {
    int nomor;
    string tanggal, waktu, kasir;
    long long subtotal, diskon, pajak, total, bayar, kembali;
    int diskonPersen;
};

void createList(list &L);
bool isEmpty(list L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertLast(list &L, address P);
void deleteFirst(list &L, address &P);
void deleteAfter(list &L, address Prec, address &P);
address findElm(list L, string kode);
int nbList(list L);
bool hapusByKode(list &L, string kode);
void hapusSemua(list &L);

string rupiah(long long n);
string waktuSekarang(const char* format);
string spasi(const string &s, int w);
string kanan(const string &s, int w);
string hurufBesar(string s);
string bacaTeks(const string &prompt);
long long bacaAngka(const string &prompt, long long mn, long long mx);

//barang
void isiDataAwal(list &katalog);
void tampilKatalog(list katalog);
void tambahBarang(list &katalog);
void ubahBarang(list &katalog);
void hapusBarang(list &katalog);
void menuBarang(list &katalog);

//transaksi dan struk
void tampilKeranjang(list keranjang);
void tambahKeKeranjang(list katalog, list &keranjang);
void hapusDariKeranjang(list &keranjang);
void cetakStruk(ostream &out, list keranjang, infoStruk s);
void bayar(list &katalog, list &keranjang, string kasir, int &nomorStruk);
void menuTransaksi(list &katalog, string kasir, int &nomorStruk);

//menu utama
void menuUtama();

#endif
