#include "kasir.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>

void createList(list &L) {
    L.first = Nil;
}

bool isEmpty(list L) {
    return L.first == Nil;
}

address alokasi(infotype x) {
    address P = new elmlist;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertLast(list &L, address P) {
    if (isEmpty(L)) {
        L.first = P;
    } else {
        address Q = L.first;
        while (Q->next != Nil) Q = Q->next;
        Q->next = P;
    }
}

void deleteFirst(list &L, address &P) {
    P = L.first;
    L.first = P->next;
    P->next = Nil;
}

void deleteAfter(list &L, address Prec, address &P) {
    (void)L;
    P = Prec->next;
    Prec->next = P->next;
    P->next = Nil;
}

address findElm(list L, string kode) {
    address P = L.first;
    while (P != Nil && hurufBesar(P->info.kode) != hurufBesar(kode)) P = P->next;
    return P;
}

int nbList(list L) {
    int n = 0;
    address P = L.first;
    while (P != Nil) {
        n++;
        P = P->next;
    }
    return n;
}

bool hapusByKode(list &L, string kode) {
    address P = L.first, Prec = Nil;
    while (P != Nil && hurufBesar(P->info.kode) != hurufBesar(kode)) {
        Prec = P;
        P = P->next;
    }
    if (P == Nil) return false;
    address X;
    if (Prec == Nil) deleteFirst(L, X);
    else deleteAfter(L, Prec, X);
    dealokasi(X);
    return true;
}

void hapusSemua(list &L) {
    while (!isEmpty(L)) {
        address X;
        deleteFirst(L, X);
        dealokasi(X);
    }
}

string rupiah(long long n) {
    string s = to_string(n < 0 ? -n : n), out;
    int c = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        out += s[i];
        if (++c % 3 == 0 && i != 0) out += '.';
    }
    reverse(out.begin(), out.end());
    return (n < 0 ? "-" : "") + out;
}

string waktuSekarang(const char* format) {
    time_t t = time(NULL);
    tm* lt = localtime(&t);
    char buf[32];
    strftime(buf, sizeof(buf), format, lt);
    return buf;
}

string spasi(const string &s, int w) {
    return (int)s.size() >= w ? s.substr(0, w) : s + string(w - s.size(), ' ');
}

string kanan(const string &s, int w) {
    return (int)s.size() >= w ? s : string(w - s.size(), ' ') + s;
}

string hurufBesar(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

string bacaTeks(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    if (!cin) exit(0);
    return s;
}

long long bacaAngka(const string &prompt, long long mn, long long mx) {
    while (true) {
        string s = bacaTeks(prompt);
        try {
            size_t pos;
            long long v = stoll(s, &pos);
            if (pos == s.size() && v >= mn && v <= mx) return v;
        } catch (...) {}
        cout << "  Input tidak valid (angka " << mn << " - " << mx << ").\n";
    }
}

//Barang
void isiDataAwal(list &katalog) {
    insertLast(katalog, alokasi(item{"B001", "Beras 5kg", 65000, 20}));
    insertLast(katalog, alokasi(item{"B002", "Minyak 1L", 18000, 30}));
    insertLast(katalog, alokasi(item{"B003", "Gula 1kg", 16000, 25}));
    insertLast(katalog, alokasi(item{"B004", "Telur 1kg", 28000, 15}));
    insertLast(katalog, alokasi(item{"B005", "Mie Instan", 3500, 100}));
}

void tampilKatalog(list katalog) {
    cout << "\n" << spasi("Kode", 8) << spasi("Nama", 20) << kanan("Harga", 12) << kanan("Stok", 8)
         << "\n" << string(48, '-') << "\n";
    if (isEmpty(katalog)) cout << "(belum ada barang)\n";
    address P = katalog.first;
    while (P != Nil) {
        cout << spasi(P->info.kode, 8) << spasi(P->info.nama, 20)
             << kanan(rupiah(P->info.harga), 12) << kanan(to_string(P->info.jumlah), 8) << "\n";
        P = P->next;
    }
}

void tambahBarang(list &katalog) {
    item x;
    x.kode = bacaTeks("Kode barang : ");
    if (x.kode.empty() || findElm(katalog, x.kode) != Nil) {
        cout << "  Kode kosong atau sudah dipakai.\n";
        return;
    }
    x.nama = bacaTeks("Nama barang : ");
    if (x.nama.empty()) {
        cout << "  Nama tidak boleh kosong.\n";
        return;
    }
    x.harga = bacaAngka("Harga       : ", 1, 1000000000);
    x.jumlah = (int)bacaAngka("Stok        : ", 0, 1000000);
    insertLast(katalog, alokasi(x));
    cout << "  Barang ditambahkan.\n";
}

void ubahBarang(list &katalog) {
    address P = findElm(katalog, bacaTeks("Kode barang yang diubah: "));
    if (P == Nil) {
        cout << "  Barang tidak ditemukan.\n";
        return;
    }
    P->info.harga = bacaAngka("Harga baru : ", 1, 1000000000);
    P->info.jumlah = (int)bacaAngka("Stok baru  : ", 0, 1000000);
    cout << "  Barang diperbarui.\n";
}

void hapusBarang(list &katalog) {
    if (hapusByKode(katalog, bacaTeks("Kode barang yang dihapus: "))) cout << "  Barang dihapus.\n";
    else cout << "  Barang tidak ditemukan.\n";
}

void menuBarang(list &katalog) {
    int p;
    do {
        cout << "\n== KELOLA BARANG ==\n[1] Lihat [2] Tambah [3] Ubah [4] Hapus [0] Kembali\n";
        p = (int)bacaAngka("Pilih: ", 0, 4);
        if (p == 1) tampilKatalog(katalog);
        else if (p == 2) tambahBarang(katalog);
        else if (p == 3) ubahBarang(katalog);
        else if (p == 4) hapusBarang(katalog);
    } while (p != 0);
}

//Transaksi dan struk
void tampilKeranjang(list keranjang) {
    cout << "\nKeranjang:\n";
    if (isEmpty(keranjang)) {
        cout << "  (kosong)\n";
        return;
    }
    int no = 1;
    long long sub = 0;
    address P = keranjang.first;
    while (P != Nil) {
        long long st = P->info.harga * P->info.jumlah;
        cout << "  " << no << ". " << spasi(P->info.nama, 16) << " x" << spasi(to_string(P->info.jumlah), 4)
             << kanan(rupiah(st), 12) << "\n";
        sub += st;
        no++;
        P = P->next;
    }
    cout << "  Subtotal sementara: " << rupiah(sub) << "\n";
}

void tambahKeKeranjang(list katalog, list &keranjang) {
    address B = findElm(katalog, bacaTeks("Kode barang: "));
    if (B == Nil) {
        cout << "  Kode tidak ditemukan.\n";
        return;
    }
    address K = findElm(keranjang, B->info.kode);
    int tersedia = B->info.jumlah - (K != Nil ? K->info.jumlah : 0);
    if (tersedia <= 0) {
        cout << "  Stok habis.\n";
        return;
    }
    cout << "  " << B->info.nama << " @ " << rupiah(B->info.harga) << " (tersedia " << tersedia << ")\n";
    int j = (int)bacaAngka("Jumlah: ", 1, tersedia);
    if (K != Nil) {
        K->info.jumlah += j;
    } else {
        item x = B->info;
        x.jumlah = j;
        insertLast(keranjang, alokasi(x));
    }
}

void hapusDariKeranjang(list &keranjang) {
    if (isEmpty(keranjang)) {
        cout << "  Keranjang kosong.\n";
        return;
    }
    if (hapusByKode(keranjang, bacaTeks("Kode barang yang dihapus: "))) cout << "  Item dihapus.\n";
    else cout << "  Item tidak ada di keranjang.\n";
}

void cetakStruk(ostream &out, list keranjang, infoStruk s) {
    const int LEBAR = 42;
    string dbl(LEBAR, '='), sgl(LEBAR, '-');
    string t1 = NAMA_TOKO, t2 = "Terima kasih atas kunjungan Anda";

    out << dbl << "\n" << string((LEBAR - t1.size()) / 2, ' ') << t1 << "\n" << dbl << "\n";
    out << "No. Struk : TRX-" << s.nomor << "\n";
    out << "Tanggal   : " << s.tanggal << " " << s.waktu << "\n";
    out << "Kasir     : " << s.kasir << "\n" << sgl << "\n";
    out << spasi("Barang", 15) << kanan("Qty", 4) << kanan("Harga", 11) << kanan("Subtotal", 12) << "\n" << sgl << "\n";
    address P = keranjang.first;
    while (P != Nil) {
        out << spasi(P->info.nama, 15) << kanan(to_string(P->info.jumlah), 4)
            << kanan(rupiah(P->info.harga), 11) << kanan(rupiah(P->info.harga * P->info.jumlah), 12) << "\n";
        P = P->next;
    }
    out << sgl << "\n";
    out << spasi("Subtotal", 28) << kanan(rupiah(s.subtotal), 14) << "\n";
    out << spasi("Diskon (" + to_string(s.diskonPersen) + "%)", 28) << kanan(rupiah(s.diskon), 14) << "\n";
    out << spasi("PPN (" + to_string(PPN_PERSEN) + "%)", 28) << kanan(rupiah(s.pajak), 14) << "\n";
    out << spasi("TOTAL", 28) << kanan(rupiah(s.total), 14) << "\n";
    out << spasi("Tunai", 28) << kanan(rupiah(s.bayar), 14) << "\n";
    out << spasi("Kembali", 28) << kanan(rupiah(s.kembali), 14) << "\n";
    out << dbl << "\n" << string((LEBAR - t2.size()) / 2, ' ') << t2 << "\n";
}

void bayar(list &katalog, list &keranjang, string kasir, int &nomorStruk) {
    infoStruk s;
    s.subtotal = 0;
    address P = keranjang.first;
    while (P != Nil) {
        s.subtotal += P->info.harga * P->info.jumlah;
        P = P->next;
    }
    s.diskonPersen = (int)bacaAngka("Diskon (%) 0-100: ", 0, 100);
    s.diskon = s.subtotal * s.diskonPersen / 100;
    s.pajak = (s.subtotal - s.diskon) * PPN_PERSEN / 100;
    s.total = s.subtotal - s.diskon + s.pajak;
    cout << "\nTotal yang harus dibayar: Rp " << rupiah(s.total) << "\n";

    while (true) {
        s.bayar = bacaAngka("Uang bayar (0 = batal): Rp ", 0, 100000000000LL);
        if (s.bayar == 0) {
            cout << "  Pembayaran dibatalkan.\n";
            return;
        }
        if (s.bayar >= s.total) break;
        cout << "  Uang kurang Rp " << rupiah(s.total - s.bayar) << ".\n";
    }
    s.kembali = s.bayar - s.total;
    s.nomor = nomorStruk++;
    s.tanggal = waktuSekarang("%Y-%m-%d");
    s.waktu = waktuSekarang("%H:%M");
    s.kasir = kasir;

    //kurangi stok katalog
    P = keranjang.first;
    while (P != Nil) {
        address B = findElm(katalog, P->info.kode);
        if (B != Nil) B->info.jumlah -= P->info.jumlah;
        P = P->next;
    }

    //cetak ke layar dan simpan ke file
    cout << "\n";
    cetakStruk(cout, keranjang, s);
    string namaFile = "struk_TRX-" + to_string(s.nomor) + ".txt";
    ofstream f(namaFile.c_str());
    if (f) {
        cetakStruk(f, keranjang, s);
        cout << "\nStruk disimpan: " << namaFile << "\n";
    }
    hapusSemua(keranjang);
}

void menuTransaksi(list &katalog, string kasir, int &nomorStruk) {
    list keranjang;
    createList(keranjang);
    int p;
    do {
        tampilKeranjang(keranjang);
        cout << "\n[1] Tambah barang  [2] Hapus item  [3] Lihat katalog  [4] Bayar  [0] Batal\n";
        p = (int)bacaAngka("Pilih: ", 0, 4);
        if (p == 1) {
            tambahKeKeranjang(katalog, keranjang);
        } else if (p == 2) {
            hapusDariKeranjang(keranjang);
        } else if (p == 3) {
            tampilKatalog(katalog);
        } else if (p == 4) {
            if (isEmpty(keranjang)) {
                cout << "  Keranjang kosong.\n";
            } else {
                bayar(katalog, keranjang, kasir, nomorStruk);
                if (isEmpty(keranjang)) p = 0;  // transaksi selesai
            }
        }
    } while (p != 0);
    if (!isEmpty(keranjang)) cout << "  Transaksi dibatalkan.\n";
    hapusSemua(keranjang);
}

//menu utama
void menuUtama() {
    list katalog;
    createList(katalog);
    isiDataAwal(katalog);
    int nomorStruk = 1;

    cout << "=== " << NAMA_TOKO << " : APLIKASI KASIR ===\n";
    string kasir = bacaTeks("Nama kasir: ");
    if (kasir.empty()) kasir = "Kasir";

    int p;
    do {
        cout << "\n===== MENU UTAMA =====\n1. Transaksi Baru\n2. Kelola Barang\n0. Keluar\n";
        p = (int)bacaAngka("Pilih: ", 0, 2);
        if (p == 1) menuTransaksi(katalog, kasir, nomorStruk);
        else if (p == 2) menuBarang(katalog);
    } while (p != 0);

    hapusSemua(katalog);
    cout << "Sampai jumpa!\n";
}
