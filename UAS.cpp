
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// =====================================================
// STRUKTUR DATA PAKET WISATA
// Data digunakan untuk Soal Nomor 1 dan Nomor 2
// =====================================================

struct Package {
    int id;
    string name;
    string category;
    int price;
};

// =====================================================
// DATA PAKET WISATA
// Berdasarkan tabel pada halaman 6-7 soal UAS
// =====================================================

vector<Package> packages = {
    {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
    {202, "Camping Bukit Holbung", "Alam", 200000},
    {203, "Snorkeling Pulau Weh", "Alam", 350000},
    {204, "Sunrise Gunung Sibayak", "Alam", 175000},
    {205, "Wisata Danau Toba & Samosir", "Alam", 250000},

    {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
    {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
    {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
    {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
    {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},

    {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
    {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
    {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
    {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
    {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},

    {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
    {217, "Wahana Air Waterpark", "Hiburan", 100000},
    {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
    {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
    {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
};

// =====================================================
// FUNGSI MENAMPILKAN DATA PAKET
// =====================================================

void tampilkanPaket(const vector<Package>& data) {

    cout << "\n";
    cout << "============================================================\n";
    cout << "                  DAFTAR PAKET WISATA\n";
    cout << "============================================================\n";

    cout << left
         << setw(8) << "ID"
         << setw(43) << "Nama Paket"
         << setw(13) << "Kategori"
         << "Harga Tiket\n";

    cout << "------------------------------------------------------------\n";

    for (const auto& p : data) {

        cout << left
             << setw(8) << p.id
             << setw(43) << p.name
             << setw(13) << p.category
             << "Rp " << p.price << endl;
    }

    cout << "============================================================\n";
}

// =====================================================
// SOAL NOMOR 1
// SORTING BERDASARKAN KATEGORI DAN HARGA
// =====================================================

void sortingPaket() {

    vector<Package> data = packages;

    int pilihan;

    cout << "\n=== SORTING PAKET WISATA ===\n";
    cout << "1. Berdasarkan Kategori\n";
    cout << "2. Harga Termurah ke Termahal\n";
    cout << "3. Harga Termahal ke Termurah\n";
    cout << "Pilih: ";

    cin >> pilihan;

    if (pilihan == 1) {

        // Sorting berdasarkan kategori A-Z.
        // Jika kategori sama, urutkan berdasarkan harga.

        sort(data.begin(), data.end(),
            [](const Package& a, const Package& b) {

                if (a.category != b.category) {
                    return a.category < b.category;
                }

                return a.price < b.price;
            }
        );

        cout << "\nPaket berhasil diurutkan berdasarkan kategori.\n";

    }

    else if (pilihan == 2) {

        // Sorting harga dari termurah ke termahal.

        sort(data.begin(), data.end(),
            [](const Package& a, const Package& b) {
                return a.price < b.price;
            }
        );

        cout << "\nPaket berhasil diurutkan dari harga termurah.\n";

    }

    else if (pilihan == 3) {

        // Sorting harga dari termahal ke termurah.

        sort(data.begin(), data.end(),
            [](const Package& a, const Package& b) {
                return a.price > b.price;
            }
        );

        cout << "\nPaket berhasil diurutkan dari harga termahal.\n";

    }

    else {

        cout << "\nPilihan tidak valid!\n";
        return;

    }

    tampilkanPaket(data);
}

// =====================================================
// SOAL NOMOR 2
// HASH TABLE UNTUK PENCARIAN ID PAKET
// =====================================================

class HashTable {

private:

    // Ukuran tabel hash.
    static const int SIZE = 31;

    // Menggunakan Separate Chaining.
    vector<list<Package>> table;

    // Fungsi hash untuk menentukan indeks.
    int hashFunction(int id) {

        return id % SIZE;

    }

public:

    // Constructor untuk membuat Hash Table.
    HashTable() {

        table.resize(SIZE);

    }

    // Memasukkan data paket ke Hash Table.
    void insert(Package p) {

        int index = hashFunction(p.id);

        table[index].push_back(p);

    }

    // Mencari paket berdasarkan ID.
    void search(int id) {

        int index = hashFunction(id);

        // Memeriksa isi linked list pada indeks hash.
        for (const auto& p : table[index]) {

            if (p.id == id) {

                cout << "\n=== PAKET DITEMUKAN ===\n";

                cout << "ID Paket     : " << p.id << endl;
                cout << "Nama Paket   : " << p.name << endl;
                cout << "Kategori     : " << p.category << endl;
                cout << "Harga Tiket  : Rp " << p.price << endl;

                return;

            }

        }

        cout << "\nPaket dengan ID " << id
             << " tidak ditemukan!\n";

    }

};

// =====================================================
// MENU UTAMA
// =====================================================

int main() {

    HashTable hashTable;

    // Memasukkan seluruh paket ke Hash Table.
    for (const auto& p : packages) {

        hashTable.insert(p);

    }

    int pilihan;

    do {

        cout << "\n========================================\n";
        cout << "       NUSANTARA TOUR & TRAVEL\n";
        cout << "========================================\n";

        cout << "1. Sorting Paket Wisata (Soal 1)\n";
        cout << "2. Pencarian ID Paket (Soal 2)\n";
        cout << "0. Keluar\n";

        cout << "Pilih Menu: ";
        cin >> pilihan;

        switch (pilihan) {

            case 1:
                sortingPaket();
                break;

            case 2: {

                int id;

                cout << "\nMasukkan ID Paket: ";
                cin >> id;

                hashTable.search(id);

                break;

            }

            case 0:
                cout << "\nTerima kasih!\n";
                break;

            default:
                cout << "\nPilihan tidak valid!\n";

        }

    } while (pilihan != 0);

    return 0;

}
