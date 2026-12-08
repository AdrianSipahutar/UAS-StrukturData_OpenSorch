#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <unordered_map>
#include <cctype>
#include <queue>
#include <stack>

using namespace std;

// =====================================================
// STRUKTUR DATA PAKET WISATA
// Data digunakan untuk Soal Nomor 1, 2, 3, dan 4
// =====================================================

struct Package {
    int id;
    string name;
    string category;
    int price;
};

struct Booking {
    int id;
    vector<Package> packages;
    int total;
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

        sort(data.begin(), data.end(),
            [](const Package& a, const Package& b) {
                return a.price < b.price;
            }
        );

        cout << "\nPaket berhasil diurutkan dari harga termurah.\n";

    }

    else if (pilihan == 3) {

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

    static const int SIZE = 31;
    vector<list<Package>> table;

    int hashFunction(int id) {

        return id % SIZE;

    }

public:

    HashTable() {

        table.resize(SIZE);

    }

    void insert(Package p) {

        int index = hashFunction(p.id);

        table[index].push_back(p);

    }

    void search(int id) {

        int index = hashFunction(id);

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
// SOAL NOMOR 3
// SEARCHING PAKET BERDASARKAN NAMA DESTINASI ATAU HARGA 
// =====================================================

string hurufKecil(string text) {
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char character) {
            return static_cast<char>(tolower(character));
        }
    );
    return text;
}

void pencarianPaket() {
    int pilihan;

    cout << "\n=== PENCARIAN PAKET WISATA ===\n";
    cout << "1. Berdasarkan nama destinasi/paket\n";
    cout << "2. Berdasarkan kisaran harga\n";
    cout << "0. Kembali\n";
    cout << "Pilih: ";
    cin >> pilihan;

    if (pilihan == 0) {
        return;
    }

    if (pilihan != 1 && pilihan != 2) {
        cout << "\nPilihan tidak valid!\n";
        return;
    }

    int metode;
    cout << "Metode pencarian:\n";
    cout << "1. Linear Search\n";
    cout << "2. Binary Search\n";
    cout << "Pilih: ";
    cin >> metode;

    if (metode != 1 && metode != 2) {
        cout << "\nMetode pencarian tidak valid!\n";
        return;
    }

    vector<Package> hasil;

    if (pilihan == 1) {
        string kataKunci;
        cout << "Masukkan nama destinasi/paket: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, kataKunci);
        kataKunci = hurufKecil(kataKunci);

        if (kataKunci.empty()) {
            cout << "\nKata kunci tidak boleh kosong!\n";
            return;
        }

        if (metode == 1) {
            for (const auto& paket : packages) {
                if (hurufKecil(paket.name).find(kataKunci) != string::npos) {
                    hasil.push_back(paket);
                }
            }
        } else {
            vector<Package> data = packages;
            sort(data.begin(), data.end(),
                [](const Package& a, const Package& b) {
                    return hurufKecil(a.name) < hurufKecil(b.name);
                }
            );

            auto posisi = lower_bound(data.begin(), data.end(), kataKunci,
                [](const Package& paket, const string& nama) {
                    return hurufKecil(paket.name) < nama;
                }
            );

            if (posisi != data.end() && hurufKecil(posisi->name) == kataKunci) {
                hasil.push_back(*posisi);
            } else {
                cout << "\nBinary Search nama memerlukan nama paket yang tepat.\n";
            }
        }
    } else {
        int hargaMinimum, hargaMaksimum;
        cout << "Harga minimum (Rp): ";
        cin >> hargaMinimum;
        cout << "Harga maksimum (Rp): ";
        cin >> hargaMaksimum;

        if (hargaMinimum < 0 || hargaMaksimum < hargaMinimum) {
            cout << "\nKisaran harga tidak valid!\n";
            return;
        }

        if (metode == 1) {
            for (const auto& paket : packages) {
                if (paket.price >= hargaMinimum && paket.price <= hargaMaksimum) {
                    hasil.push_back(paket);
                }
            }
        } else {
            vector<Package> data = packages;
            sort(data.begin(), data.end(),
                [](const Package& a, const Package& b) {
                    return a.price < b.price;
                }
            );

            auto awal = lower_bound(data.begin(), data.end(), hargaMinimum,
                [](const Package& paket, int harga) {
                    return paket.price < harga;
                }
            );
            auto akhir = upper_bound(data.begin(), data.end(), hargaMaksimum,
                [](int harga, const Package& paket) {
                    return harga < paket.price;
                }
            );
            hasil.assign(awal, akhir);
        }
    }

    if (hasil.empty()) {
        cout << "\nPaket tidak ditemukan pada kriteria tersebut.\n";
    } else {
        cout << "\nDitemukan " << hasil.size() << " paket.\n";
        tampilkanPaket(hasil);
    }
}

// =====================================================
// SOAL NOMOR 4
// MANAJEMEN ITINERARY DAN RIWAYAT BOOKING
// =====================================================

void tampilkanItinerary(const vector<Package>& itinerary) {
    if (itinerary.empty()) {
        cout << "\nItinerary masih kosong.\n";
        return;
    }

    tampilkanPaket(itinerary);
    int total = 0;
    for (const auto& paket : itinerary) {
        total += paket.price;
    }
    cout << "Total itinerary: Rp " << total << endl;
}

void tambahKeItinerary(vector<Package>& itinerary) {
    int id;
    cout << "\nMasukkan ID paket yang ingin ditambahkan: ";
    cin >> id;

    auto paket = find_if(packages.begin(), packages.end(),
        [id](const Package& item) {
            return item.id == id;
        }
    );

    if (paket == packages.end()) {
        cout << "\nPaket dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    auto sudahAda = find_if(itinerary.begin(), itinerary.end(),
        [id](const Package& item) {
            return item.id == id;
        }
    );
    if (sudahAda != itinerary.end()) {
        cout << "\nPaket tersebut sudah ada di itinerary.\n";
        return;
    }

    itinerary.push_back(*paket);
    cout << "\nPaket berhasil ditambahkan ke itinerary.\n";
}

void hapusDariItinerary(vector<Package>& itinerary) {
    int id;
    cout << "\nMasukkan ID paket yang ingin dihapus: ";
    cin >> id;

    auto paket = find_if(itinerary.begin(), itinerary.end(),
        [id](const Package& item) {
            return item.id == id;
        }
    );

    if (paket == itinerary.end()) {
        cout << "\nPaket tersebut tidak ada di itinerary.\n";
        return;
    }

    itinerary.erase(paket);
    cout << "\nPaket berhasil dihapus dari itinerary.\n";
}

void checkout(vector<Package>& itinerary,
              unordered_map<int, Booking>& riwayat,
              int& idBookingBerikutnya) {
    if (itinerary.empty()) {
        cout << "\nItinerary kosong. Tambahkan paket sebelum checkout.\n";
        return;
    }

    Booking booking;
    booking.id = idBookingBerikutnya++;
    booking.packages = itinerary;
    booking.total = 0;
    for (const auto& paket : booking.packages) {
        booking.total += paket.price;
    }

    riwayat.emplace(booking.id, booking);
    itinerary.clear();

    cout << "\nPemesanan berhasil dikonfirmasi!\n";
    cout << "ID Booking    : " << booking.id << endl;
    cout << "Jumlah paket  : " << booking.packages.size() << endl;
    cout << "Total harga   : Rp " << booking.total << endl;
}

void cariRiwayatBooking(const unordered_map<int, Booking>& riwayat) {
    int id;
    cout << "\nMasukkan ID Booking: ";
    cin >> id;

    auto booking = riwayat.find(id);
    if (booking == riwayat.end()) {
        cout << "\nBooking dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    cout << "\n=== DETAIL BOOKING ===\n";
    cout << "ID Booking: " << booking->second.id << endl;
    tampilkanPaket(booking->second.packages);
    cout << "Total harga: Rp " << booking->second.total << endl;
}

// =====================================================
// SOAL NOMOR 5
// SIMULASI REKOMENDASI URUTAN KUNJUNGAN WISATA (BFS & DFS)
// =====================================================

struct TitikWisata {
    int idPaket;
    string nama;
};

void tambahJalur(vector<vector<int>>& graf, int u, int v) {
    graf[u].push_back(v);
    graf[v].push_back(u);
}

void traversalBFS(const vector<vector<int>>& graf, const vector<TitikWisata>& titik, int mulai) {
    int n = static_cast<int>(graf.size());
    vector<bool> visited(n, false);
    queue<int> q;

    visited[mulai] = true;
    q.push(mulai);

    cout << "\n=== REKOMENDASI URUTAN KUNJUNGAN (BFS) ===\n";
    cout << "(Menelusuri lokasi terdekat per tahap/level dari Titik " << mulai << ")\n";

    int langkah = 1;
    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        cout << langkah++ << ". Titik " << curr << " - " << titik[curr].nama;
        if (titik[curr].idPaket != 0) {
            cout << " (ID: " << titik[curr].idPaket << ")";
        }
        cout << "\n";

        for (int tetangga : graf[curr]) {
            if (!visited[tetangga]) {
                visited[tetangga] = true;
                q.push(tetangga);
            }
        }
    }
}

void traversalDFS(const vector<vector<int>>& graf, const vector<TitikWisata>& titik, int mulai) {
    int n = static_cast<int>(graf.size());
    vector<bool> visited(n, false);
    stack<int> st;

    st.push(mulai);

    cout << "\n=== REKOMENDASI URUTAN KUNJUNGAN (DFS) ===\n";
    cout << "(Menelusuri rute secara mendalam hingga ujung cabang dari Titik " << mulai << ")\n";

    int langkah = 1;
    while (!st.empty()) {
        int curr = st.top();
        st.pop();

        if (visited[curr]) {
            continue;
        }
        visited[curr] = true;

        cout << langkah++ << ". Titik " << curr << " - " << titik[curr].nama;
        if (titik[curr].idPaket != 0) {
            cout << " (ID: " << titik[curr].idPaket << ")";
        }
        cout << "\n";

        for (int i = static_cast<int>(graf[curr].size()) - 1; i >= 0; --i) {
            int tetangga = graf[curr][i];
            if (!visited[tetangga]) {
                st.push(tetangga);
            }
        }
    }
}

void simulasiRuteWisata() {
    vector<TitikWisata> titik;
    titik.push_back({0, "Bandara / Terminal Pusat"});

    int jumlahDestinasi = min(8, static_cast<int>(packages.size()));
    for (int i = 0; i < jumlahDestinasi; ++i) {
        titik.push_back({packages[i].id, packages[i].name});
    }

    int jumlahTitik = static_cast<int>(titik.size());
    vector<vector<int>> graf(jumlahTitik);

    tambahJalur(graf, 0, 1);
    tambahJalur(graf, 0, 2);
    tambahJalur(graf, 0, 3);
    tambahJalur(graf, 1, 4);
    tambahJalur(graf, 1, 5);
    tambahJalur(graf, 2, 6);
    tambahJalur(graf, 3, 7);
    tambahJalur(graf, 3, 8);

    cout << "\n============================================================\n";
    cout << "    SIMULASI REKOMENDASI URUTAN KUNJUNGAN WISATA (GRAF)\n";
    cout << "============================================================\n";
    cout << "Daftar Titik Wisata & Koneksi Jalur:\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < jumlahTitik; ++i) {
        cout << "Titik " << i << " : " << titik[i].nama;
        if (titik[i].idPaket != 0) {
            cout << " (ID: " << titik[i].idPaket << ")";
        }
        cout << "\n   Terhubung ke -> ";

        for (size_t j = 0; j < graf[i].size(); ++j) {
            cout << "Titik " << graf[i][j];
            if (j + 1 < graf[i].size()) {
                cout << ", ";
            }
        }
        cout << "\n";
    }

    traversalBFS(graf, titik, 0);
    traversalDFS(graf, titik, 0);
}

// =====================================================
// SOAL NOMOR 6
// HITUNG RUTE TERPENDEK & BIAYA TRANSPORTASI (DIJKSTRA)
// =====================================================

struct JalurBerbobot {
    int tujuan;
    int jarakKm;
};

void tambahJalurBerbobot(vector<vector<JalurBerbobot>>& graf, int u, int v, int jarakKm) {
    graf[u].push_back({v, jarakKm});
    graf[v].push_back({u, jarakKm});
}

void hitungRuteTerpendek() {
    const int TARIF_PER_KM = 3500;
    const int INF = numeric_limits<int>::max();

    // Menggunakan daftar titik wisata yang sama (Titik 0 s.d. Titik 8)
    vector<TitikWisata> titik;
    titik.push_back({0, "Bandara / Terminal Pusat"});

    int jumlahDestinasi = min(8, static_cast<int>(packages.size()));
    for (int i = 0; i < jumlahDestinasi; ++i) {
        titik.push_back({packages[i].id, packages[i].name});
    }

    int n = static_cast<int>(titik.size());
    vector<vector<JalurBerbobot>> graf(n);

    // Menyusun graf berbobot (jarak dalam kilometer) beserta jalur alternatif
    tambahJalurBerbobot(graf, 0, 1, 25);
    tambahJalurBerbobot(graf, 0, 2, 40);
    tambahJalurBerbobot(graf, 0, 3, 18);
    tambahJalurBerbobot(graf, 1, 4, 15);
    tambahJalurBerbobot(graf, 1, 5, 30);
    tambahJalurBerbobot(graf, 2, 5, 12); // Jalur penghubung alternatif
    tambahJalurBerbobot(graf, 2, 6, 10);
    tambahJalurBerbobot(graf, 3, 7, 22);
    tambahJalurBerbobot(graf, 3, 8, 14);
    tambahJalurBerbobot(graf, 6, 7, 8);  // Jalur penghubung alternatif

    cout << "\n============================================================\n";
    cout << "    HITUNG RUTE TERPENDEK & BIAYA TRANSPORTASI (DIJKSTRA)\n";
    cout << "============================================================\n";
    cout << "Daftar Titik Lokasi Wisata:\n";
    cout << "------------------------------------------------------------\n";
    for (int i = 0; i < n; ++i) {
        cout << "Titik " << i << " : " << titik[i].nama;
        if (titik[i].idPaket != 0) {
            cout << " (ID: " << titik[i].idPaket << ")";
        }
        cout << "\n";
    }

    cout << "\nDaftar Jalur & Jarak Antar Lokasi:\n";
    cout << "------------------------------------------------------------\n";
    for (int u = 0; u < n; ++u) {
        for (const auto& edge : graf[u]) {
            if (u < edge.tujuan) {
                cout << "Titik " << u << " <--> Titik " << edge.tujuan
                     << " : " << edge.jarakKm << " km\n";
            }
        }
    }

    int tujuan;
    cout << "\nPilih nomor Titik Wisata tujuan (1 - " << n - 1 << "): ";
    cin >> tujuan;

    if (tujuan < 1 || tujuan >= n) {
        cout << "\nNomor titik wisata tidak valid!\n";
        return;
    }

    // Algoritma Dijkstra dari Titik 0
    vector<int> jarak(n, INF);
    vector<int> parent(n, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    jarak[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > jarak[u]) {
            continue;
        }

        for (const auto& edge : graf[u]) {
            int v = edge.tujuan;
            int bobot = edge.jarakKm;

            if (jarak[u] != INF && jarak[u] + bobot < jarak[v]) {
                jarak[v] = jarak[u] + bobot;
                parent[v] = u;
                pq.push({jarak[v], v});
            }
        }
    }

    if (jarak[tujuan] == INF) {
        cout << "\nRute menuju Titik " << tujuan << " tidak ditemukan.\n";
        return;
    }

    // Rekonstruksi jalur terpendek dari Titik 0 ke tujuan
    vector<int> rute;
    for (int curr = tujuan; curr != -1; curr = parent[curr]) {
        rute.push_back(curr);
    }
    reverse(rute.begin(), rute.end());

    long long totalBiaya = static_cast<long long>(jarak[tujuan]) * TARIF_PER_KM;

    cout << "\n=== HASIL PERHITUNGAN RUTE TERPENDEK ===\n";
    cout << "Asal           : Titik 0 (" << titik[0].nama << ")\n";
    cout << "Tujuan         : Titik " << tujuan << " (" << titik[tujuan].nama << ")\n";
    cout << "Rute Terpendek : ";
    for (size_t i = 0; i < rute.size(); ++i) {
        cout << "Titik " << rute[i] << " (" << titik[rute[i]].nama << ")";
        if (i + 1 < rute.size()) {
            cout << " -> ";
        }
    }
    cout << "\nTotal Jarak    : " << jarak[tujuan] << " km\n";
    cout << "Tarif per km   : Rp " << TARIF_PER_KM << "\n";
    cout << "Estimasi Biaya : Rp " << totalBiaya << "\n";
}

// =====================================================
// SOAL NOMOR 7
// PERENCANAAN JALUR SHUTTLE BUS WISATA
// MINIMUM SPANNING TREE (ALGORITMA KRUSKAL + UNION-FIND)
// =====================================================

struct SisiJalur {
    int u;
    int v;
    int jarakKm;
};

class DisjointSet {

private:
    vector<int> parent;
    vector<int> peringkat;

public:

    DisjointSet(int n) : parent(n), peringkat(n, 0) {

        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

    }

    int cari(int x) {

        if (parent[x] != x) {
            parent[x] = cari(parent[x]);
        }

        return parent[x];

    }

    bool gabung(int a, int b) {

        int akarA = cari(a);
        int akarB = cari(b);

        if (akarA == akarB) {
            return false;
        }

        if (peringkat[akarA] < peringkat[akarB]) {
            swap(akarA, akarB);
        }

        parent[akarB] = akarA;

        if (peringkat[akarA] == peringkat[akarB]) {
            peringkat[akarA]++;
        }

        return true;

    }

};

void perencanaanJalurShuttle() {
    vector<TitikWisata> titik;
    titik.push_back({0, "Bandara / Terminal Pusat"});

    int jumlahDestinasi = min(9, static_cast<int>(packages.size()));
    for (int i = 0; i < jumlahDestinasi; ++i) {
        titik.push_back({packages[i].id, packages[i].name});
    }

    int n = static_cast<int>(titik.size());

    vector<SisiJalur> daftarJalur = {
        {0, 1, 5},
        {0, 2, 3},
        {0, 4, 7},
        {1, 3, 4},
        {1, 5, 6},
        {2, 4, 2},
        {2, 6, 9},
        {3, 5, 3},
        {3, 7, 8},
        {4, 6, 5},
        {4, 8, 6},
        {5, 7, 4},
        {5, 9, 7},
        {6, 8, 3},
        {7, 9, 2},
        {8, 9, 5}
    };

    cout << "\n============================================================\n";
    cout << "    PERENCANAAN JALUR SHUTTLE BUS WISATA (MST - KRUSKAL)\n";
    cout << "============================================================\n";
    cout << "Daftar Titik Wisata:\n";
    cout << "------------------------------------------------------------\n";
    for (int i = 0; i < n; ++i) {
        cout << "Titik " << i << " : " << titik[i].nama;
        if (titik[i].idPaket != 0) {
            cout << " (ID: " << titik[i].idPaket << ")";
        }
        cout << "\n";
    }

    cout << "\nDaftar Seluruh Jalur Kandidat:\n";
    cout << "------------------------------------------------------------\n";
    int totalSemuaJalur = 0;
    for (const auto& j : daftarJalur) {
        cout << "Titik " << j.u << " <--> Titik " << j.v
             << " : " << j.jarakKm << " km\n";
        totalSemuaJalur += j.jarakKm;
    }

    sort(daftarJalur.begin(), daftarJalur.end(),
        [](const SisiJalur& a, const SisiJalur& b) {
            if (a.jarakKm != b.jarakKm) {
                return a.jarakKm < b.jarakKm;
            }
            if (a.u != b.u) {
                return a.u < b.u;
            }
            return a.v < b.v;
        }
    );

    DisjointSet himpunan(n);
    vector<SisiJalur> jalurTerpilih;
    int totalJarak = 0;

    cout << "\nProses Algoritma Kruskal:\n";
    cout << "------------------------------------------------------------\n";

    int langkah = 1;
    for (const auto& j : daftarJalur) {

        cout << setw(2) << right << langkah++ << ". Titik " << j.u
             << " - Titik " << j.v << " (" << j.jarakKm << " km) : ";

        if (himpunan.gabung(j.u, j.v)) {
            jalurTerpilih.push_back(j);
            totalJarak += j.jarakKm;
            cout << "DIPILIH\n";
        } else {
            cout << "dilewati (membentuk siklus)\n";
        }

        if (static_cast<int>(jalurTerpilih.size()) == n - 1) {
            break;
        }
    }

    if (static_cast<int>(jalurTerpilih.size()) != n - 1) {
        cout << "\nGraf tidak terhubung sepenuhnya, MST tidak dapat dibentuk.\n";
        return;
    }

    cout << left;
    cout << "\n=== HASIL JALUR SHUTTLE BUS MINIMUM (MST) ===\n";
    cout << "------------------------------------------------------------\n";
    for (size_t i = 0; i < jalurTerpilih.size(); ++i) {
        const auto& j = jalurTerpilih[i];
        cout << i + 1 << ". Titik " << j.u << " (" << titik[j.u].nama << ")\n"
             << "   <--> Titik " << j.v << " (" << titik[j.v].nama << ")"
             << " : " << j.jarakKm << " km\n";
    }
    cout << "------------------------------------------------------------\n";
    cout << "Jumlah jalur terpilih      : " << jalurTerpilih.size() << " jalur\n";
    cout << "Total jarak shuttle minimum: " << totalJarak << " km\n";
    cout << "Total jarak seluruh jalur  : " << totalSemuaJalur << " km\n";
    cout << "Penghematan jarak          : " << totalSemuaJalur - totalJarak << " km\n";
}

// =====================================================
// MENU UTAMA
// =====================================================

int main() {

    HashTable hashTable;
    vector<Package> itinerary;
    unordered_map<int, Booking> riwayatBooking;
    int idBookingBerikutnya = 1001;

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
        cout << "3. Pencarian Paket berdasarkan Nama/Harga (Soal 3)\n";
        cout << "4. Manajemen Itinerary & Booking (Soal 4)\n";
        cout << "5. Simulasi Rekomendasi Urutan Kunjungan Wisata (Soal 5)\n";
        cout << "6. Hitung Rute Terpendek & Biaya Transportasi (Soal 6)\n";
        cout << "7. Perencanaan Jalur Shuttle Bus Wisata (Soal 7)\n";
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

            case 3:
                pencarianPaket();
                break;

            case 4: {
                int pilihanItinerary;

                cout << "\n=== MANAJEMEN ITINERARY & BOOKING ===\n";
                cout << "1. Tambah Paket ke Itinerary\n";
                cout << "2. Hapus Paket dari Itinerary\n";
                cout << "3. Lihat Itinerary\n";
                cout << "4. Konfirmasi Pemesanan (Checkout)\n";
                cout << "5. Detail Riwayat berdasarkan ID Booking\n";
                cout << "Pilih: ";
                cin >> pilihanItinerary;

                switch (pilihanItinerary) {
                    case 1:
                        tambahKeItinerary(itinerary);
                        break;
                    case 2:
                        hapusDariItinerary(itinerary);
                        break;
                    case 3:
                        tampilkanItinerary(itinerary);
                        break;
                    case 4:
                        checkout(itinerary, riwayatBooking, idBookingBerikutnya);
                        break;
                    case 5:
                        cariRiwayatBooking(riwayatBooking);
                        break;
                    default:
                        cout << "\nPilihan tidak valid!\n";
                }
                break;
            }

            case 5:
                simulasiRuteWisata();
                break;

            case 6:
                hitungRuteTerpendek();
                break;

            case 7:
                perencanaanJalurShuttle();
                break;

            case 0:
                cout << "\nTerima kasih!\n";
                break;

            default:
                cout << "\nPilihan tidak valid!\n";

        }

    } while (pilihan != 0);

    return 0;

}
