#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

using namespace std;

struct barang {
  int kodeunik;
  string namabarang;
  double hargabeli;
  double hargajual;
  int jumlahstok;
  string namapromo;
  int diskon;
  double hargasetelahdiskon;
};

barang baru;
// 1. Ubah jadi 3 Dimensi: [Lapisan Kode Unik][Baris][Kolom Barang]
vector<barang> daftarbarang;

void PemberianPromo() {
  int pilihdiskon;
  double diskon;
  cout << "Silahkan memilih salah satu:\n1. Nataru (40%)\n2. Imlek (35%)\n3. "
          "Ramadhan (40%)\n4. Input sendiri\nPilihan: ";
  cin >> pilihdiskon;

  if (pilihdiskon == 1) {
    diskon = 40;
    baru.namapromo = "Nataru";
    baru.hargasetelahdiskon =
        baru.hargajual - (baru.hargajual * (diskon / 100));
    baru.diskon = 40;
  } else if (pilihdiskon == 2) {
    diskon = 35;
    baru.namapromo = "Imlek";
    baru.hargasetelahdiskon =
        baru.hargajual - (baru.hargajual * (diskon / 100));
    baru.diskon = 35;
  } else if (pilihdiskon == 3) {
    diskon = 40;
    baru.namapromo = "Ramadhan";
    baru.hargasetelahdiskon =
        baru.hargajual - (baru.hargajual * (diskon / 100));
    baru.diskon = 40;
  } else {
    cout << "Nama promo: ";
    cin.ignore(); // Membersihkan buffer sebelum getline
    getline(cin, baru.namapromo);
    cout << "Diskon (%): ";
    cin >> diskon;
    baru.hargasetelahdiskon =
        baru.hargajual - (baru.hargajual * (diskon / 100));
    baru.diskon = diskon;
  }
}

void TambahBarang() {
  while (true) {
    char pilihan;
    cout << "\nSELAMAT DATANG DI OPSI TAMBAH BARANG\n";

    // Pengecekan kode unik agar tidak duplikat
    while (true) {
      cout << "Masukkan angka unik untuk barang: ";
      cin >> baru.kodeunik;

      bool duplikat = false;
      for (int i = 0; i < daftarbarang.size(); i++) {
        if (daftarbarang[i].kodeunik == baru.kodeunik) {
          duplikat = true;
          break;
        }
      }

      if (duplikat) {
        cout << "Kode unik sudah digunakan! Silahkan masukkan angka lain.\n ";
      } else {
        break; // Kode unik aman, lanjut ke input berikutnya
      }
    }

    cout << "Masukkan nama barang: ";
    cin.ignore(); // Wajib ada agar input nama barang tidak ter-skip
    getline(cin, baru.namabarang);

    cout << "Harga beli: ";
    cin >> baru.hargabeli;
    cout << "Harga jual: ";
    cin >> baru.hargajual;
    cout << "jumlah stok: ";
    cin >> baru.jumlahstok;

    cout << "Tambahkan promo? (y/n): ";
    cin >> pilihan;
    if (pilihan == 'y' || pilihan == 'Y') {
      PemberianPromo();
    } else {
      baru.hargasetelahdiskon = baru.hargajual;
      baru.namapromo = "Tidak ada promo";
      baru.diskon = 0; // Supaya tidak muncul angka acak memori saat tanpa promo
    }

    // Buat lapisan 3D baru untuk kodeunik yang sudah terjamin unik
    daftarbarang.push_back(baru);

    cout << "Ingin menambah barang lagi? (y/n): ";
    cin >> pilihan;
    if (!(pilihan == 'y' || pilihan == 'Y')) {
      break;
    }
  }
}

void RestockBarang() {
  if (daftarbarang.empty()) {
    cout << "isi barang dulu lawak\n";
    return;
  }
  int koderestock;
  while (true) {
    cout << "\nMasukkan kode unik barang yang ingin di restock: ";
    cin >> koderestock;
    bool indexKetemu = false;
    int i = 0;
    for (int i = 0; i < daftarbarang.size(); i++) {
      if (daftarbarang[i].kodeunik == koderestock) {
        indexKetemu = true;
        break;
      }
    }
    int jumlahrestock;
    if (indexKetemu == true) {
      cout << "nama barang: " << daftarbarang[i].namabarang
           << "\nstok saat ini: " << daftarbarang[i].jumlahstok
           << "\n\nmasukkan jumlah yang di restock: ";
      cin >> jumlahrestock;

      cout << "Stok terbaru sudah di tambahkan!\nBarang: "
           << daftarbarang[i].namabarang
           << "\nstok sebelumnya: " << daftarbarang[i].jumlahstok << endl;
      daftarbarang[i].jumlahstok = daftarbarang[i].jumlahstok + jumlahrestock;
      cout << "stok sesudah: " << daftarbarang[i].jumlahstok << endl;
      break;
    } else {
      cout << "kode unik gaada di daftar. Nipu kah?";
    }
  }
}

void HapusBarang() {
  // Pengaman agar tidak terjebak infinite loop jika daftar masih kosong
  if (daftarbarang.empty()) {
    cout
        << "\nDaftar barang masih kosong! Tidak ada data yang bisa  dihapus.\n";
    return;
  }

  int kodeHapus;
  while (true) {
    cout << "\nMasukkan kode unik barang yang ingin dihapus: ";
    cin >> kodeHapus;

    int indexKetemu = -1;
    // Telusuri setiap lapisan kode unik
    for (int i = 0; i < daftarbarang.size(); i++) {
      if (daftarbarang[i].kodeunik == kodeHapus) {
        indexKetemu = i;
        break;
      }
    }

    if (indexKetemu != -1) {
      string namaBarang = daftarbarang[indexKetemu].namabarang;
      // Hapus seluruh lapisan pada indeks yang ditemukan
      daftarbarang.erase(daftarbarang.begin() + indexKetemu);
      cout << "Barang \"" << namaBarang << "\" (Kode: " << kodeHapus
           << ") berhasil dihapus!\n";
      break; // Keluar dari loop karena barang sudah ketemu & dihapus
    } else {
      cout << "Kode unik tidak ada di daftar barang! Silahkan coba lagi.\n";
    }
  }
}

void tampilbarang() {

  cout << fixed << setprecision(0);

  cout << "\n=================================================================="
          "================================================================\n";
  // Bagian Header Tabel
  cout << left << setw(5) << "No" << "| " << setw(11) << "Kode Unik" << "| "
       << setw(22) << "Nama Barang" << "| " << setw(14) << "Harga Beli" << "| "
       << setw(14) << "Harga Jual" << "| " << setw(22) << "Promo" << "| "
       << setw(15) << "Harga Promo" << "| " << setw(13) << "jumlah stok";
  cout << "\n=================================================================="
          "================================================================\n";

  // 3. Loop 3 tingkat (i = lapisan kodeunik, j = baris, k = kolom)
  int no = 1;
  for (int i = 0; i < daftarbarang.size(); i++) {
    string teksPromo = daftarbarang[i].namapromo + " (" +
                       to_string(daftarbarang[i].diskon) + "%)";
    cout << left << setw(5) << no++ << "| " << setw(11)
         << daftarbarang[i].kodeunik << "| " << setw(22)
         << daftarbarang[i].namabarang << "| " << setw(14)
         << daftarbarang[i].hargabeli << "| " << setw(14)
         << daftarbarang[i].hargajual << "| " << setw(22) << teksPromo << "| "
         << setw(15) << daftarbarang[i].hargasetelahdiskon << "| "
         << daftarbarang[i].jumlahstok << endl;
  }
  cout << "===================================================================="
          "==============================================================\n";

  // Cek dulu apakah ada barang yang stoknya kurang dari 5
  bool adaStokTipis = false;
  for (int i = 0; i < daftarbarang.size(); i++) {
    if (daftarbarang[i].jumlahstok < 5) {
      adaStokTipis = true;
      break;
    }
  }

  // Tabel peringatan hanya akan muncul jika adaStokTipis bernilai true
  if (adaStokTipis) {
    cout << "\n\nPERINGATAN: DAFTAR BARANG DENGAN STOK KURANG DARI 5\n";
    cout
        << "=================================================================="
           "================================================================\n";
    cout << left << setw(5) << "No" << "| " << setw(11) << "Kode Unik" << "| "
         << setw(22) << "Nama Barang" << "| " << setw(14) << "Harga Beli"
         << "| " << setw(14) << "Harga Jual" << "| " << setw(22) << "Promo"
         << "| " << setw(15) << "Harga Promo" << "| " << setw(13)
         << "jumlah stok";
    cout << "\n================================================================"
            "=================================================================="
            "\n";

    int noTipis = 1;
    for (int i = 0; i < daftarbarang.size(); i++) {
      if (daftarbarang[i].jumlahstok < 5) {
        string teksPromo = daftarbarang[i].namapromo + " (" +
                           to_string(daftarbarang[i].diskon) + "%)";

        cout << left << setw(5) << noTipis++ << "| " << setw(11)
             << daftarbarang[i].kodeunik << "| " << setw(22)
             << daftarbarang[i].namabarang << "| " << setw(14)
             << daftarbarang[i].hargabeli << "| " << setw(14)
             << daftarbarang[i].hargajual << "| " << setw(22) << teksPromo
             << "| " << setw(15) << daftarbarang[i].hargasetelahdiskon << "| "
             << daftarbarang[i].jumlahstok << endl;
      }
    }
  } else {
    cout << "semua stok aman diatas 5";
  }
}
