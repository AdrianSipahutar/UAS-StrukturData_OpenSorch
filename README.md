# OpenSorch
- **Nama Kelompok:** OpenSorch	
- **Anggota Kelompok:**
  1. Jibran Diaz	251401006
  2. Adrian Ricardo Sipahutar	251401069
  3. Tengku Hafiz Novandi	251401039
  4. M. Raffi Ghifari Razly	251401042
  5. Albima Rasya	251401045

# NUSANTARA TOUR & TRAVEL
### Aplikasi Sistem Pariwisata dan Travel
**UAS Praktikum Struktur Data – Versi B**

## Deskripsi Program

Nusantara Tour & Travel merupakan aplikasi berbasis terminal (CLI) yang dikembangkan menggunakan bahasa pemrograman C++. Aplikasi ini dirancang untuk membantu pengguna dalam mengelola paket wisata, melakukan pencarian destinasi, menyusun itinerary, mengelola pemesanan, serta merencanakan perjalanan wisata secara efisien.

Program ini mengimplementasikan berbagai konsep struktur data dan algoritma, mulai dari Sorting, Hash Table, Searching, Array, Graph Traversal, Shortest Path, hingga Minimum Spanning Tree (MST).

Data yang dikelola terdiri dari 20 paket wisata dengan empat kategori, yaitu Alam, Kuliner, Sejarah, dan Hiburan. Setiap paket memiliki ID, nama paket, kategori, dan harga tiket.

## Fitur dan Implementasi Struktur Data

### 1. Sorting Paket Wisata

Fitur ini digunakan untuk mengurutkan daftar paket wisata berdasarkan kategori maupun harga tiket.

Terdapat tiga pilihan pengurutan:
- Berdasarkan kategori paket wisata.
- Berdasarkan harga termurah ke termahal.
- Berdasarkan harga termahal ke termurah.

**Algoritma:** Menggunakan algoritma `sort()` dari Standard Template Library (STL) C++ dengan custom comparator berupa lambda function. Pengurutan kategori dilakukan secara alfabetis, kemudian berdasarkan harga jika kategorinya sama.

### 2. Pencarian Paket Berdasarkan ID (Hash Table)

Fitur ini memungkinkan pengguna mencari informasi paket wisata secara langsung menggunakan ID paket.

Informasi yang ditampilkan meliputi ID, nama paket, kategori, dan harga tiket.

**Struktur Data:** Menggunakan Hash Table dengan metode Separate Chaining. Fungsi hash menggunakan operasi modulo (`id % SIZE`) untuk menentukan indeks penyimpanan. Jika terjadi collision, data disimpan dalam linked list pada indeks yang sama.

Dengan demikian, pencarian paket dapat dilakukan secara efisien berdasarkan ID.

### 3. Pencarian Paket Berdasarkan Nama atau Harga

Fitur ini memungkinkan pengguna menemukan paket wisata berdasarkan nama destinasi atau rentang harga tertentu.

Tersedia dua metode pencarian:
- **Linear Search:** Memeriksa setiap data paket satu per satu hingga menemukan data yang sesuai dengan kriteria.
- **Binary Search:** Mengurutkan data terlebih dahulu, kemudian menggunakan `lower_bound()` dan `upper_bound()` untuk menemukan posisi data yang dicari.

Pencarian nama menggunakan perbandingan huruf kecil agar tidak membedakan penggunaan huruf kapital. Binary Search nama menggunakan nama paket yang tepat, sedangkan pencarian harga dapat menghasilkan beberapa paket dalam rentang yang ditentukan.

### 4. Manajemen Itinerary dan Riwayat Booking

Fitur ini digunakan untuk mengelola rencana perjalanan wisata sebelum pengguna melakukan pemesanan.

Fitur yang tersedia:
- Menambahkan paket wisata ke itinerary berdasarkan ID.
- Menghapus paket wisata dari itinerary.
- Melihat daftar paket beserta total harga.
- Melakukan checkout atau konfirmasi pemesanan.
- Melihat detail riwayat booking berdasarkan ID Booking.

**Struktur Data:** Menggunakan `vector` sebagai penyimpanan itinerary dan daftar paket dalam booking, serta `unordered_map` untuk menyimpan dan mencari riwayat pemesanan berdasarkan ID Booking.

Ketika checkout dilakukan, data itinerary disalin ke dalam riwayat booking, total harga dihitung, dan itinerary dikosongkan untuk pemesanan berikutnya.

### 5. Simulasi Rekomendasi Urutan Kunjungan Wisata (BFS & DFS)

Fitur ini menyimulasikan urutan kunjungan wisata berdasarkan hubungan antar lokasi yang direpresentasikan dalam bentuk graf.

Titik awal perjalanan adalah Bandara / Terminal Pusat (Titik 0), kemudian program menelusuri lokasi-lokasi yang saling terhubung.

Terdapat dua metode traversal:
- **Breadth First Search (BFS):** Menggunakan Queue untuk mengunjungi lokasi berdasarkan tingkat kedekatan atau level dari titik awal.
- **Depth First Search (DFS):** Menggunakan Stack untuk menelusuri suatu cabang sedalam mungkin sebelum kembali ke cabang lainnya.

Hasil kedua algoritma ditampilkan sehingga pengguna dapat membandingkan urutan penelusuran lokasi wisata.

### 6. Perhitungan Rute Terpendek dan Biaya Transportasi (Dijkstra)

Fitur ini digunakan untuk menentukan rute terpendek dari Bandara / Terminal Pusat (Titik 0) menuju titik wisata yang dipilih pengguna.

Setiap hubungan antar lokasi direpresentasikan sebagai graf berbobot, dengan bobot berupa jarak dalam kilometer.

**Algoritma:** Menggunakan Dijkstra dengan bantuan `priority_queue` untuk menentukan titik dengan jarak sementara terkecil. Program memperbarui jarak minimum setiap kali ditemukan jalur yang lebih pendek.

Selain menghitung total jarak, program juga merekonstruksi jalur perjalanan menggunakan array `parent`.

Biaya transportasi dihitung menggunakan rumus:

**Total Biaya = Total Jarak × Rp3.500/km**

Hasil yang ditampilkan meliputi lokasi asal, tujuan, urutan rute terpendek, total jarak, tarif per kilometer, dan estimasi biaya transportasi.

### 7. Perencanaan Jalur Shuttle Bus Wisata (Minimum Spanning Tree)

Fitur ini digunakan untuk menentukan jaringan jalur shuttle bus yang menghubungkan seluruh titik wisata dengan total jarak seminimal mungkin.

Setiap jalur antar lokasi memiliki bobot berupa jarak dalam kilometer. Program memilih jalur-jalur terbaik tanpa membentuk siklus, sehingga seluruh titik tetap terhubung.

**Algoritma:** Menggunakan Kruskal dengan struktur data Disjoint Set Union (DSU) atau Union-Find.

Proses implementasinya:
1. Mengurutkan seluruh jalur berdasarkan jarak dari yang terkecil.
2. Memeriksa apakah dua titik pada jalur berasal dari kelompok yang berbeda menggunakan fungsi `cari()`.
3. Menggabungkan kedua kelompok menggunakan fungsi `gabung()` jika tidak membentuk siklus.
4. Mengulangi proses hingga diperoleh sebanyak N-1 jalur terpilih.

Program menggunakan teknik Path Compression dan Union by Rank untuk mengoptimalkan operasi Union-Find.

Hasil akhirnya menampilkan jalur shuttle bus terpilih, jumlah jalur, total jarak minimum, total jarak seluruh jalur kandidat, serta penghematan jarak.

## Video Presentasi

Link YouTube: [Masukkan Link Video Presentasi]

---

**Nusantara Tour & Travel**  
*Explore Indonesia, Discover New Experiences.*
