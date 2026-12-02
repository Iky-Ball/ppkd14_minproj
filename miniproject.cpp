#include <iostream>
#include <string>
#include <vector>
using namespace std;

/* Struktur Buku digunakan untuk mengelompokkan data yang dimiliki setiap buku,
   yaitu ID, judul, pengarang, penerbit, dan status ketersediannya. */
struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

/* Fungsi tampilkanMenu() digunakan untuk menampilkan lima pilihan
   yang dapat dipilih siswa selama program dijalankan. */
void tampilkanMenu() {
    cout << "\nPilihan menu:\n";
    cout << "    1. Lihat tabel ('T')\n";
    cout << "    2. Lihat pinjaman saya ('S')\n";
    cout << "    3. Pinjam buku ('P')\n";
    cout << "    4. Kembalikan buku ('K')\n";
    cout << "    5. Keluar ('L')\n";
}

/* Fungsi tampilkanTabel() menerima daftar buku dan menampilkan semua
   atributnya dalam bentuk tabel. Status true ditampilkan sebagai 1,
   sedangkan status false ditampilkan sebagai 0. */
void tampilkanTabel(const vector<Buku> &daftarBuku) {
    cout << "\nID | JUDUL   | PENGARANG   | PENERBIT   | TERSEDIA\n";
    cout << "-----------------------------------------------\n";

    // Perulangan for dijalankan untuk setiap buku dalam daftar.
    for (const Buku &buku : daftarBuku) {
        cout << buku.id << " | " << buku.judul
                        << " | " << buku.pengarang
                        << " | " << buku.penerbit
                        << " | " << (buku.tersedia ? 1 : 0) << '\n';
    }
}

/* Fungsi idDipinjam() digunakan untuk memeriksa apakah sebuah ID buku
   terdapat dalam daftar buku yang dipinjam siswa. */
bool idDipinjam(const vector<string> &pinjaman, const string &id) {
    // Perulangan membandingkan ID input dengan setiap ID dalam pinjaman.
    for (const string &idPinjaman : pinjaman) {
        if (idPinjaman == id)
            return true;
    }
    return false;
}

/* Fungsi cariBuku() digunakan untuk mencari posisi buku berdasarkan ID.
   Fungsi mengembalikan -1 apabila buku tidak ditemukan dalam daftar. */
int cariBuku(const vector<Buku> &daftarBuku, const string &id) {
    for (int i = 0; i < (int)daftarBuku.size(); i++) {
        if (daftarBuku[i].id == id)
            return i;
    }
    return -1;
}

int main() {
    /* Data awal program disimpan dalam vector, dengan setiap elemen
       berisi ID, judul, pengarang, penerbit, dan status ketersediaan buku. */
    vector<Buku> daftarBuku = {
        {"01", "judul1 ", "pengarang1 ", "penerbit1 ", true},
        {"02", "judul2 ", "pengarang2 ", "penerbit2 ", false},
        {"03", "judul3 ", "pengarang3 ", "penerbit3 ", false},
        {"04", "judul4 ", "pengarang4 ", "penerbit4 ", false}
    };

    /* Nomor siswa dan daftar buku yang sudah dipinjam disimpan
       sebagai identitas serta data pinjaman awal siswa. */
    string nomorSiswa = "007";
    vector<string> pinjaman = {"02", "04"};

    cout << "Selamat datang di perpustakaan sekolah!\n";

    /* Perulangan while digunakan agar menu ditampilkan berulang kali
       sampai siswa memilih opsi keluar dengan input 'L'. */
    while (true) {
        tampilkanMenu();
        cout << "Your input: ";

        char pilihan;
        cin >> pilihan;

        /* Konversi huruf kecil menjadi huruf besar agar input tidak
           terpengaruh oleh penggunaan huruf kapital atau nonkapital. */
        if (pilihan >= 'a' && pilihan <= 'z')
            pilihan = pilihan - 'a' + 'A';

        // Pilihan T memanggil fungsi untuk menampilkan semua data buku.
        if (pilihan == 'T') {
            tampilkanTabel(daftarBuku);
        }
        // Pilihan S menampilkan identitas siswa dan daftar buku pinjamannya.
        else if (pilihan == 'S') {
            cout << "\nNomor siswa " << nomorSiswa << " sedang meminjam buku ";

            // Perulangan for mencetak setiap ID pinjaman beserta pemisah koma.
            for (int i = 0; i < (int)pinjaman.size(); i++) {
                cout << pinjaman[i];
                if (i < (int)pinjaman.size() - 1)
                    cout << ", ";
            }
            cout << '\n';

            if (pinjaman.empty())
                cout << "Siswa tidak sedang meminjam buku.\n";
        }
        // Pilihan P memproses permintaan peminjaman buku.
        else if (pilihan == 'P') {
            // Siswa hanya diperbolehkan meminjam maksimal dua buku.
            if (pinjaman.size() >= 2) {
                cout << "\nAnda sudah meminjam 2 buku, tidak bisa meminjam lagi\n";
            } else {
                cout << "\nTulis ID buku yang akan dipinjam:\n";
                cout << "Your input: ";

                string id;
                cin >> id;

                /* Fungsi cariBuku() digunakan untuk mendapatkan posisi buku
                   berdasarkan ID yang dimasukkan siswa. */
                int index = cariBuku(daftarBuku, id);

                // Nilai -1 menunjukkan bahwa ID buku tidak ditemukan.
                if (index == -1) {
                    cout << "\nMohon maaf buku " << id << " tidak ada di dalam daftar\n";
                }
                // Status false menunjukkan bahwa buku sedang dipinjam.
                else if (!daftarBuku[index].tersedia) {
                    cout << "\nMohon maaf buku sedang dipinjam.\n";
                } else {
                    /* Jika buku tersedia, status diubah menjadi false dan ID
                       buku ditambahkan ke daftar pinjaman siswa. */
                    daftarBuku[index].tersedia = false;
                    pinjaman.push_back(id);
                    cout << "\nSiswa " << nomorSiswa
                         << " telah berhasil meminjam buku " << id << '\n';
                }
            }
        } else if (pilihan == 'K') {
            // Pilihan K meminta ID buku yang akan dikembalikan siswa.
            cout << "\nTulis ID buku yang akan dikembalikan:\n";
            cout << "Your input: ";

            string id;
            cin >> id;

            int index = cariBuku(daftarBuku, id);

            /* Pengembalian ditolak jika buku tidak ada atau tidak tercatat
               sebagai pinjaman siswa. */
            if (index == -1 || !idDipinjam(pinjaman, id)) {
                cout << "\nBuku " << id << " tidak tercatat sebagai pinjaman siswa\n";
            } else {
                // Status buku diubah menjadi tersedia.
                daftarBuku[index].tersedia = true;

                /* Perulangan mencari ID pada daftar pinjaman lalu menghapusnya
                   dengan erase() agar daftar pinjaman siswa diperbarui. */
                for (int i = 0; i < (int)pinjaman.size(); i++) {
                    if (pinjaman[i] == id) {
                        pinjaman.erase(pinjaman.begin() + i);
                        break;
                    }
                }
                cout << "\nSiswa " << nomorSiswa 
                     << " telah berhasil mengembalikan buku " << id << '\n';
            }
        } else if (pilihan == 'L') {
            // Pilihan L menghentikan perulangan dan menutup program.
            cout << "\nProgram ditutup\nTerima kasih\n";
            break;
        } else {
            // Input selain T, S, P, K, dan L dianggap tidak valid.
            cout << "\nInput tidak ada di pilihan menu\n";
        }
    }
    return 0;
}




