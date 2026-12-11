// =====================================================
//  PROJECT UAS ALGORITMA & PEMROGRAMAN
//  Program Pendataan Mahasiswa dan Nilai
// =====================================================
//  Nama  :
//  NIM   :
//  Kelas :
// =====================================================
#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

// -----------------------------------------------------
//  STRUCT: satu "paket" data untuk satu mahasiswa
// -----------------------------------------------------
struct Mahasiswa {
    string nim;
    string nama;
    double tugas;
    double uts;
    double uas;
    double na;      // nilai akhir (disimpan)
};

// -----------------------------------------------------
//  DATA GLOBAL
//  Catatan: jangan beri nama array "data", karena
//  bentrok dengan std::data dan menyebabkan error.
// -----------------------------------------------------
const int MAKS = 100;       // kapasitas maksimal
Mahasiswa mhs[MAKS];        // tempat menyimpan semua mahasiswa
int jumlahData = 0;         // jumlah data yang sudah terisi

// =====================================================
//  UTILITAS LAYAR
// =====================================================

// Membersihkan layar (Windows: cls, Linux/Mac: clear)
void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// =====================================================
//  FUNGSI PEMBANTU                        [MINGGU 1]
// =====================================================

// Meminta input nilai dengan label tertentu, misalnya
// inputNilai("Tugas"). Ulangi sampai nilai 0-100.
double inputNilai(string label) {
    double nilai;
    do {
        cout << label << " (0-100): ";
        cin >> nilai;

        if (cin.fail()) {
            cin.clear(); // reset failbit
            cin.ignore(1000, '\n'); // buang input yang salah
            cout << "Input tidak valid. Silakan masukkan angka." << endl;
            nilai = -1;
            continue;
        }

        if (nilai < 0 || nilai > 100) {
            cout << "Nilai harus antara 0-100. Silakan coba lagi." << endl;
        }
    } while (nilai < 0 || nilai > 100);
    return nilai;
}

// Menghitung nilai akhir:
// 30% tugas + 30% UTS + 40% UAS
double hitungNA(double tugas, double uts, double uas) {
    return 0.3 * tugas + 0.3 * uts + 0.4 * uas;
}

// Mengubah nilai akhir menjadi predikat:
//  >= 85        : A
//  >= 80 - < 85 : AB
//  >= 70 - < 80 : B
//  >= 65 - < 70 : BC
//  >= 60 - < 65 : C
//  >= 50 - < 60 : D
//  >= 0  - < 50 : E
// Predikat TIDAK disimpan, cukup dihitung saat ditampilkan.
string nilaiHuruf(double na) {
    if (na >= 85) return "A";
    else if (na >= 80) return "AB";
    else if (na >= 70) return "B";
    else if (na >= 65) return "BC";
    else if (na >= 60) return "C";
    else if (na >= 50) return "D";
    else return "E";
}

// =====================================================
//  FITUR MENU
// =====================================================

void tampilkanMenu() {
    bersihkanLayar();
    cout << "==================================" << endl;
    cout << "   PENDATAAN NILAI MAHASISWA" << endl;
    cout << "==================================" << endl;
    cout << "1. Tampilkan daftar" << endl;
    cout << "2. Tambah data" << endl;
    cout << "3. Cari data" << endl;
    cout << "4. Edit data" << endl;
    cout << "5. Hapus data" << endl;
    cout << "6. Urutkan data" << endl;
    cout << "0. Keluar" << endl;
    cout << "----------------------------------" << endl;
    cout << "Pilih menu: ";
}

// [MINGGU 1] Menambah satu data mahasiswa
// - cek dulu apakah data sudah penuh (jumlahData >= MAKS)
// - input NIM dan Nama (nama boleh berisi spasi: pakai getline)
// - input nilai tugas, UTS, UAS dengan inputNilai()
// - hitung nilai akhir dengan hitungNA()
// - simpan ke mhs[jumlahData], lalu jumlahData bertambah 1
void tambahData() {
    if (jumlahData >= MAKS) {
        cout << "Data sudah penuh. Tidak bisa menambah data baru." << endl;
        return;
    }

    Mahasiswa m;

    cout << "=== TAMBAH DATA ===" << endl;
    cout << "NIM  : ";
    cin >> m.nim;
    cin.ignore(1000, '\n');        // buang Enter sisa cin >>

    cout << "Nama : ";
    getline(cin, m.nama);

    m.tugas = inputNilai("Tugas");
    m.uts   = inputNilai("UTS");
    m.uas   = inputNilai("UAS");
    m.na    = hitungNA(m.tugas, m.uts, m.uas);

    mhs[jumlahData] = m;
    jumlahData++;

    cout << "\nData berhasil ditambahkan!" << endl;
}

// [MINGGU 1] Menampilkan semua data dalam bentuk tabel
// Kolom: No, NIM, Nama, Tugas, UTS, UAS, Akhir, Predikat
// Kalau belum ada data, tampilkan "Belum ada data."
void tampilkanDaftar() {
    if (jumlahData == 0) {
        cout << "Belum ada data." << endl;
        return;
    }

    cout << "=== DAFTAR MAHASISWA ===" << endl;
    cout << left << setw(5) << "No"
         << setw(15) << "NIM"
         << setw(25) << "Nama"
         << right << setw(8) << "Tugas"
         << setw(8) << "UTS"
         << setw(8) << "UAS"
         << setw(8) << "Akhir"
         << setw(10) << "Predikat" << endl;
    cout << string(85, '-') << endl;

    for (int i = 0; i < jumlahData; i++) {
        const Mahasiswa& m = mhs[i];
        cout << left << setw(5) << (i + 1)
             << setw(15) << m.nim
             << setw(25) << m.nama
             << right << setw(8)  << fixed << setprecision(2) << m.tugas
             << setw(8)  << fixed << setprecision(2) << m.uts
             << setw(8)  << fixed << setprecision(2) << m.uas
             << setw(8)  << fixed << setprecision(2) << m.na
             << setw(10)          << nilaiHuruf(m.na)
             << endl;
    }
}

// [MINGGU BERIKUTNYA] Sequential search berdasarkan NIM
// return indeks kalau ketemu, -1 kalau tidak ketemu
int cariNIM(string target) {
    // TODO
    return -1;
}

// [MINGGU BERIKUTNYA] Mencari dan menampilkan data berdasarkan NIM
void cariData() {
    // TODO
}

// [MINGGU BERIKUTNYA] Mengubah data mahasiswa
void editData() {
    // TODO
}

// [MINGGU BERIKUTNYA] Menghapus data mahasiswa
void hapusData() {
    // TODO
}

// [MINGGU BERIKUTNYA] Mengurutkan data
void urutkanData() {
    // TODO
}

// =====================================================
//  MAIN
// =====================================================
int main() {
    int pilihan;

    do {
        tampilkanMenu();
        cin >> pilihan;
        bersihkanLayar();

        switch (pilihan) {
            case 1: tampilkanDaftar(); break;
            case 2: tambahData();      break;
            case 3: cariData();        break;
            case 4: editData();        break;
            case 5: hapusData();       break;
            case 6: urutkanData();     break;
            case 0: cout << "Terima kasih!" << endl; break;
            default: cout << "Pilihan tidak valid." << endl;
        }

        if (pilihan != 0) {
            cout << "\nTekan Enter untuk kembali ke menu...";
            cin.ignore(1000, '\n');
            cin.get();
        }
    } while (pilihan != 0);

    return 0;
}
