#include <iostream>
#include <string>

using namespace std;

// Struct untuk merepresentasikan data buku (Materi Pertemuan 6 & 10)
struct Buku {
    string noID;
    string judul;
    string pengarang;
    string penerbit;
    int tersedia; // 1 = tersedia, 0 = dipinjam
};

// Struct untuk merepresentasikan data siswa dan daftar pinjamannya (Materi Pertemuan 6 & 11)
struct Siswa {
    string id;
    string pinjaman[2]; // Kapasitas maksimal 2 buku (Array statis - Pertemuan 5)
    int jumlahPinjam;
};

// Fungsi menu 'T': Menampilkan seluruh data buku dalam bentuk tabel
void tampilkanTabel(Buku daftarBuku[], int jumlahBuku) {
    cout << "ID | JUDUL | PENGARANG | PENERBIT | TERSEDIA" << endl;
    for (int i = 0; i < jumlahBuku; i++) {
        cout << daftarBuku[i].noID << " | "
             << daftarBuku[i].judul << " | "
             << daftarBuku[i].pengarang << " | "
             << daftarBuku[i].penerbit << " | "
             << daftarBuku[i].tersedia << endl;
    }
}

// Fungsi menu 'S': Menampilkan identitas siswa dan buku yang sedang dipinjam
void lihatPinjaman(Siswa siswa) {
    if (siswa.jumlahPinjam == 0) {
        cout << "Nomor siswa " << siswa.id << " tidak sedang meminjam buku" << endl;
        return;
    }

    cout << "Nomor siswa " << siswa.id << " sedang meminjam buku ";
    bool adaBukuSebelumnya = false;

    for (int j = 0; j < 2; j++) {
        // Lewati slot array yang kosong menggunakan continue (Materi Pertemuan 5)
        if (siswa.pinjaman[j] == "") {
            continue;
        }

        if (adaBukuSebelumnya) {
            cout << ", ";
        }
        cout << siswa.pinjaman[j];
        adaBukuSebelumnya = true;
    }
    cout << endl;
}

// Fungsi menu 'P': Meminjam buku dengan validasi berjenjang (Materi Pertemuan 3 & 12)
void pinjamBuku(Buku daftarBuku[], int jumlahBuku, Siswa &siswa) {
    // 1. Cek batas maksimal kuota pinjaman siswa (maksimal 2 buku)
    if (siswa.jumlahPinjam >= 2) {
        cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi" << endl;
        return;
    }

    // 2. Minta input ID buku yang akan dipinjam
    string idCari;
    cout << "Tulis ID buku yang akan dipinjam:" << endl;
    cout << "Your input: ";
    cin >> idCari;

    // 3. Cari ID buku di dalam array daftarBuku
    int indeksBuku = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].noID == idCari) {
            indeksBuku = i;
            break; // Hentikan pencarian jika buku ditemukan (Materi Pertemuan 5)
        }
    }

    // 4. Validasi jika ID buku tidak ditemukan di daftar
    if (indeksBuku == -1) {
        cout << "Mohon maaf buku " << idCari << " tidak ada di dalam daftar" << endl;
        return;
    }

    // 5. Validasi jika status buku sedang dipinjam (tersedia == 0)
    if (daftarBuku[indeksBuku].tersedia == 0) {
        cout << "Mohon maaf buku sedang dipinjam." << endl;
        return;
    }

    // 6. Proses peminjaman berhasil: ubah status buku dan catat ke pinjaman siswa
    daftarBuku[indeksBuku].tersedia = 0;

    for (int j = 0; j < 2; j++) {
        if (siswa.pinjaman[j] == "") {
            siswa.pinjaman[j] = idCari;
            break;
        }
    }

    siswa.jumlahPinjam++;
    cout << "Siswa " << siswa.id << " telah berhasil meminjam buku " << idCari << endl;
}

// Fungsi menu 'K': Mengembalikan buku dan memperbarui status ketersediaan
void kembalikanBuku(Buku daftarBuku[], int jumlahBuku, Siswa &siswa) {
    string idKembali;
    cout << "Tulis ID buku yang akan dikembalikan:" << endl;
    cout << "Your input: ";
    cin >> idKembali;

    // Cari apakah ID buku ada di dalam daftar pinjaman siswa
    int indeksPinjam = -1;
    for (int j = 0; j < 2; j++) {
        if (siswa.pinjaman[j] == idKembali) {
            indeksPinjam = j;
            break;
        }
    }

    // Validasi jika buku tidak sedang dipinjam oleh siswa
    if (indeksPinjam == -1) {
        cout << "Mohon maaf buku " << idKembali << " tidak ada di dalam daftar pinjaman Anda" << endl;
        return;
    }

    // Kosongkan slot pinjaman siswa dan kurangi jumlah pinjaman
    siswa.pinjaman[indeksPinjam] = "";
    siswa.jumlahPinjam--;

    // Ubah status buku pada daftarBuku menjadi tersedia (1)
    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].noID == idKembali) {
            daftarBuku[i].tersedia = 1;
            break;
        }
    }

    cout << "Siswa " << siswa.id << " telah berhasil mengembalikan buku " << idKembali << endl;
}

int main() {
    // Inisialisasi data awal 4 buku sesuai Skenario 1 - 2
    const int JUMLAH_BUKU = 4;
    Buku daftarBuku[JUMLAH_BUKU] = {
        {"01", "judul1", "pengarang1", "penerbit1", 1},
        {"02", "judul2", "pengarang2", "penerbit2", 0},
        {"03", "judul3", "pengarang3", "penerbit3", 0},
        {"04", "judul4", "pengarang4", "penerbit4", 0}
    };

    // Inisialisasi data awal siswa 007 sesuai Skenario 3 - 4
    Siswa siswa = {
        "007",
        {"02", "04"},
        2
    };

    cout << "Selamat datang di perpustakaan sekolah!" << endl;

    bool berjalan = true;
    char pilihan;

    // Perulangan menu utama (Materi Pertemuan 4)
    while (berjalan) {
        cout << "Pilihan menu:" << endl;
        cout << "1. Lihat tabel ('T')" << endl;
        cout << "2. Lihat pinjaman saya ('S')" << endl;
        cout << "3. Pinjam buku ('P')" << endl;
        cout << "4. Kembalikan buku ('K')" << endl;
        cout << "5. Keluar ('L')" << endl;
        cout << "Your input: ";
        cin >> pilihan;

        // Percabangan switch-case untuk menangani pilihan menu (Materi Pertemuan 4)
        switch (pilihan) {
            case 'T':
            case 't':
                tampilkanTabel(daftarBuku, JUMLAH_BUKU);
                break;

            case 'S':
            case 's':
                lihatPinjaman(siswa);
                break;

            case 'P':
            case 'p':
                pinjamBuku(daftarBuku, JUMLAH_BUKU, siswa);
                break;

            case 'K':
            case 'k':
                kembalikanBuku(daftarBuku, JUMLAH_BUKU, siswa);
                break;

            case 'L':
            case 'l':
                cout << "Program ditutup" << endl;
                cout << "Terima kasih" << endl;
                berjalan = false;
                break;

            default:
                cout << "Input tidak ada di pilihan menu" << endl;
                break;
        }
    }

    return 0;
}
