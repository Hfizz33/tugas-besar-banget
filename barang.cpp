#include "bridge.hpp"
#include <iomanip>
#include <iostream>
#include <ostream>
#include <vector>
#include <string>

using namespace std;

barang baru;
vector<barang> daftarbarang;

int ValidasiBarangGakSepi() {
  if (daftarbarang.empty()) {
    cout << "\n!! Isi barang dulu lawak\n";
    return 0;
  }
  return 1;
}

// Gunakan pass-by-reference (&) agar variabel 'baru' langsung ter-update
void AturPromoBarangBaru(barang &item) {
  item.promomulai = time(0);
  int pilihdiskon;
  double diskon = 0;

  cout << "\nSilahkan memilih salah satu: " << endl;
  cout << "[1] Nataru (40%)  Masa berlaku 17 hari" << endl;
  cout << "[2] Imlek (35%)  Masa berlaku 17 hari" << endl;
  cout << "[3] Ramadhan (40%)  Masa berlaku 30 hari" << endl;
  cout << "[4] Input sendiri" << endl;
  cout << "----------------------------" << endl;
  cout << "[>] Pilihan: ";
  cin >> pilihdiskon;

  if (pilihdiskon == 1) {
    diskon = 40;
    item.namapromo = "Nataru";
    item.masaberlaku = 17;
  } else if (pilihdiskon == 2) {
    diskon = 35;
    item.namapromo = "Imlek";
    item.masaberlaku = 17;
  } else if (pilihdiskon == 3) {
    diskon = 40;
    item.namapromo = "Ramadhan";
    item.masaberlaku = 30;
  } else {
    cout << "\nNama promo: ";
    cin.ignore();
    getline(cin, item.namapromo);
    cout << "Diskon (%) : ";
    cin >> diskon;
    cout << "Masa Berlaku (Hari) : ";
    cin >> item.masaberlaku;
  }
  cout << "\nPromo " << item.namapromo << " berhasil ditambahkan\n" << endl;

  item.diskon = diskon;
  item.hargasetelahdiskon =
      item.hargajual - (item.hargajual * (diskon / 100.0));
}

void PemberianPromo() {
  if (ValidasiBarangGakSepi() == 0) {
    return;
  }
  // isi
  while (true) {
    int kodeunik;
    cout << "masukkan kode unik pada barang: ";
    cin >> kodeunik;
    bool indexKetemu = false;
    int i = 0;
    for (; i < daftarbarang.size(); i++) {
      if (daftarbarang[i].kodeunik == kodeunik) {
        indexKetemu = true;
        break;
      }
    }
    cout << "[>] Menambah/Mengganti Promo Pada " << daftarbarang[i].namabarang << "." << endl;
    if (indexKetemu == true) {
      daftarbarang[i].promomulai = time(0);
      int pilihdiskon;
      double diskon;
      cout << "\nSilahkan memilih salah satu: " << endl;
      cout << "[1] Nataru (40%) Masa berlaku 17 hari" << endl;
      cout << "[2] Imlek (35%) Masa berlaku 17 hari" << endl;
      cout << "[3] Ramadhan (40%)  Masa berlaku 30 hari" << endl;
      cout << "[4] Input sendiri" << endl;
      cout << "----------------------------" << endl;
      cout << "[>] Pilihan: ";
      cin >> pilihdiskon;

      if (pilihdiskon == 1) {
        diskon = 40;
        daftarbarang[i].namapromo = "Nataru";
        daftarbarang[i].hargasetelahdiskon =
            daftarbarang[i].hargajual -
            (daftarbarang[i].hargajual * (diskon / 100));
        daftarbarang[i].diskon = 40;
        daftarbarang[i].masaberlaku = 17;
      } else if (pilihdiskon == 2) {
        diskon = 35;
        daftarbarang[i].namapromo = "Imlek";
        daftarbarang[i].hargasetelahdiskon =
            daftarbarang[i].hargajual -
            (daftarbarang[i].hargajual * (diskon / 100));
        daftarbarang[i].diskon = 35;
        daftarbarang[i].masaberlaku = 17;
      } else if (pilihdiskon == 3) {
        diskon = 40;
        daftarbarang[i].namapromo = "Ramadhan";
        daftarbarang[i].hargasetelahdiskon =
            daftarbarang[i].hargajual -
            (daftarbarang[i].hargajual * (diskon / 100));
        daftarbarang[i].diskon = 40;
        daftarbarang[i].masaberlaku = 30;
      } else {
        cout << "\nNama promo: ";
        cin.ignore(); // Membersihkan buffer sebelum getline
        getline(cin, daftarbarang[i].namapromo);
        cout << "Diskon (%): ";
        cin >> diskon;

        cout << "Masa Berlaku (Hari) : ";
        cin >> daftarbarang[i].masaberlaku;
        daftarbarang[i].hargasetelahdiskon =
            daftarbarang[i].hargajual -
            (daftarbarang[i].hargajual * (diskon / 100));
        daftarbarang[i].diskon = diskon;
      }

      simpancsv(daftarbarang);
      cout << "\nPromo " << daftarbarang[i].namapromo
           << " berhasil ditambahkan pada " << daftarbarang[i].namabarang << "\n";
      break;
    } else {
      cout << "!! Kode unik tidak ada di daftar\n";
    }
  }
}

void TambahBarang() {
  while (true) {
    char pilihan;
    cout << "\nSELAMAT DATANG DI OPSI TAMBAH BARANG\n";

    // Pengecekan kode unik agar tidak duplikat
    while (true) {
      cout << "Masukkan angka unik untuk barang : ";
      cin >> baru.kodeunik;

      bool duplikat = false;
      for (int i = 0; i < daftarbarang.size(); i++) {
        if (daftarbarang[i].kodeunik == baru.kodeunik) {
          duplikat = true;
          break;
        }
      }

      if (duplikat) {
        cout << "!!Kode unik sudah digunakan! Silahkan masukkan angka lain.\n ";
      } else {
        break; // Kode unik aman, lanjut ke input berikutnya
      }
    }

    int kodesementara = baru.kodeunik;
    cout << "\n[-] Masukkan nama barang : ";
    cin.ignore(); // Wajib ada agar input nama barang tidak ter-skip
    getline(cin, baru.namabarang);

    cout << "[-] Harga beli\t: ";
    cin >> baru.hargabeli;
    cout << "[-] Harga jual\t: ";
    cin >> baru.hargajual;
    cout << "[-] Jumlah stok\t: ";
    cin >> baru.jumlahstok;

    cout << "[-] Tambahkan promo? (y/n) : ";
    cin >> pilihan;
    if (pilihan == 'y' || pilihan == 'Y') {
      AturPromoBarangBaru(baru); // Langsung proses tanpa cek vector
    } else {
      baru.hargasetelahdiskon = baru.hargajual;
      baru.namapromo = "Tidak ada promo";
      baru.diskon = 0;
      baru.promomulai = 0;
      baru.masaberlaku = 0;
    }

    // Buat lapisan 3D baru untuk kodeunik yang sudah terjamin unik
    daftarbarang.push_back(baru);
    simpancsv(daftarbarang);

    cout << "Ingin menambah barang lagi? (y/n): ";
    cin >> pilihan;
    if (!(pilihan == 'y' || pilihan == 'Y')) {
      cout << "\nbarang berhasil di tambahkan!\n";
      break;
    } else {
    }
  }
}
// Struct sementara untuk menampung data penjualan sebelum diproses (buffer)
struct ItemTerjual {
  int indexAsli; // Menyimpan posisi index di daftarbarang biar gampang potong
                 // stok
  int kodeunik;
  string namabarang;
  double hargabeli;
  double hargajual; // Diambil dari hargasetelahdiskon
  int jumlahTerjual;
  double selisih; // (hargajual - hargabeli) * jumlahTerjual
};

// --- FUNGSI HITUNG TOTAL ---
int hitungTotalTerjual(const vector<ItemTerjual> &laporan) {
  int total = 0;
  for (int i = 0; i < laporan.size(); i++) {
    total += laporan[i].jumlahTerjual;
  }
  return total;
}

double hitungTotalSelisih(const vector<ItemTerjual> &laporan) {
  double total = 0;
  for (int i = 0; i < laporan.size(); i++) {
    total += laporan[i].selisih;
  }
  return total;
}

// --- FUNGSI HITUNG RATA-RATA ---
double hitungRataRata(double totalNilai, int jumlahData) {
  if (jumlahData == 0) {
    return 0; // Pengaman biar nggak error division by zero
  }
  return totalNilai / jumlahData;
}

// --- FUNGSI LAPORAN PENJUALAN HARIAN ---
void LaporanPenjualanHarian() {
  if (ValidasiBarangGakSepi() == 0) {
    return;
  }

  vector<ItemTerjual> laporanSementara;
  int kodeInput;
  char pilihan;

  while (true) {
    cout << "\nMasukkan kode unik barang yang terjual: ";
    cin >> kodeInput;

    int indexKetemu = -1;
    for (int i = 0; i < daftarbarang.size(); i++) {
      if (daftarbarang[i].kodeunik == kodeInput) {
        indexKetemu = i;
        break;
      }
    }

    if (indexKetemu == -1) {
      cout << "Kode unik tidak ditemukan! Silakan coba lagi.\n";
      continue;
    }

    // Hitung stok yang sudah masuk di laporanSementara (jaga-jaga kalau user
    // input kode yang sama 2x)
    int sudahDiLaporan = 0;
    for (int i = 0; i < laporanSementara.size(); i++) {
      if (laporanSementara[i].kodeunik == kodeInput) {
        sudahDiLaporan += laporanSementara[i].jumlahTerjual;
      }
    }
    int stokTersedia = daftarbarang[indexKetemu].jumlahstok - sudahDiLaporan;

    if (stokTersedia <= 0) {
      cout << "Stok barang \"" << daftarbarang[indexKetemu].namabarang
           << "\" sudah habis atau semuanya sudah masuk di laporan ini!\n";
      continue;
    }

    cout << "Barang ditemukan: " << daftarbarang[indexKetemu].namabarang
         << " (Stok tersedia: " << stokTersedia << ")\n";

    // Validasi input jumlah terjual
    int terjual;
    while (true) {
      cout << "Masukkan jumlah stok yang terjual hari ini: ";
      cin >> terjual;

      if (terjual <= 0) {
        cout << "Jumlah terjual harus lebih dari 0! Input ulang.\n";
      } else if (terjual > stokTersedia) {
        cout << "Melebihi stok yang tersedia (" << stokTersedia
             << ")! Silakan input ulang.\n";
      } else {
        break;
      }
    }

    // Masukkan ke buffer laporanSementara
    ItemTerjual item;
    item.indexAsli = indexKetemu;
    item.kodeunik = daftarbarang[indexKetemu].kodeunik;
    item.namabarang = daftarbarang[indexKetemu].namabarang;
    item.hargabeli = daftarbarang[indexKetemu].hargabeli;
    item.hargajual = daftarbarang[indexKetemu]
                         .hargasetelahdiskon; // Pakai harga setelah diskon
    item.jumlahTerjual = terjual;
    item.selisih = (item.hargajual - item.hargabeli) * terjual;

    laporanSementara.push_back(item);

    // --- TAMPILKAN TABEL REKAP ---
    cout << fixed << setprecision(0);
    cout << "\n================================================================"
            "========================================\n";
    cout << left << setw(11) << "Kode Unik" << "| " << setw(22) << "Nama Barang"
         << "| " << setw(14) << "Harga Beli" << "| " << setw(14) << "Harga Jual"
         << "| " << setw(15) << "Total Terjual" << "| " << setw(18)
         << "Selisih (Laba)" << "\n";
    cout << "=================================================================="
            "======================================\n";

    for (int i = 0; i < laporanSementara.size(); i++) {
      cout << left << setw(11) << laporanSementara[i].kodeunik << "| "
           << setw(22) << laporanSementara[i].namabarang << "| " << setw(14)
           << laporanSementara[i].hargabeli << "| " << setw(14)
           << laporanSementara[i].hargajual << "| " << setw(15)
           << laporanSementara[i].jumlahTerjual << "| " << setw(18)
           << laporanSementara[i].selisih << "\n";
    }
    cout << "=================================================================="
            "======================================\n";

    // Panggil fungsi hitung total & rata-rata
    int totalStokTerjual = hitungTotalTerjual(laporanSementara);
    double totalSelisih = hitungTotalSelisih(laporanSementara);
    double rataRataTerjual =
        hitungRataRata(totalStokTerjual, laporanSementara.size());
    double rataRataSelisih =
        hitungRataRata(totalSelisih, laporanSementara.size());

    cout << "Total Stok Terjual          : " << totalStokTerjual << " pcs\n";
    cout << "Total Selisih (Keuntungan)  : Rp " << totalSelisih << "\n";
    cout << "------------------------------------------------------------------"
            "--------------------------------------\n";
    cout << fixed
         << setprecision(2); // Biar rata-rata bisa nampilin desimal kalau ada
    cout << "Overall Average Terjual     : " << rataRataTerjual
         << " pcs / transaksi\n";
    cout << "Overall Average Selisih     : Rp " << rataRataSelisih
         << " / transaksi\n";
    cout << "=================================================================="
            "======================================\n";

    // Tanya user: tambah barang lagi atau langsung proses?
    cout << "\nTambah barang lagi ke laporan? (y = Tambah / n = Proses & "
            "Potong Stok): ";
    cin >> pilihan;

    if (!(pilihan == 'y' || pilihan == 'Y')) {
      // Proses pengurangan stok asli
      for (int i = 0; i < laporanSementara.size(); i++) {
        int idx = laporanSementara[i].indexAsli;
        daftarbarang[idx].jumlahstok -= laporanSementara[i].jumlahTerjual;
      }

      simpancsv(daftarbarang); // Update file CSV
      cout << "\nLaporan berhasil diproses! Stok barang telah diperbarui dan "
              "disimpan ke CSV.\n";
      break;
    }
  }
}

void RestockBarang() {
  if (ValidasiBarangGakSepi() == 0) {
    return;
  }
  int koderestock;
  while (true) {
    cout << "\nMasukkan kode unik barang yang ingin di restock: ";
    cin >> koderestock;
    bool indexKetemu = false;
    int i = 0;
    for (; i < daftarbarang.size(); i++) {
      if (daftarbarang[i].kodeunik == koderestock) {
        indexKetemu = true;
        break;
      }
    }
    int jumlahrestock;
    if (indexKetemu == true) {
      cout << "Nama barang\t: " << daftarbarang[i].namabarang
           << "\nStok saat ini\t: " << daftarbarang[i].jumlahstok
           << "\n\nMasukkan jumlah yang di restock\t: ";
      cin >> jumlahrestock;

      cout << "Stok terbaru sudah di tambahkan!\nBarang : "
           << daftarbarang[i].namabarang
           << "\nStok sebelumnya\t: " << daftarbarang[i].jumlahstok << endl;
      daftarbarang[i].jumlahstok = daftarbarang[i].jumlahstok + jumlahrestock;
      cout << "stok sesudah\t: " << daftarbarang[i].jumlahstok << endl;
      simpancsv(daftarbarang);
      break;
    } else {
      cout << "!! Kode unik tidak ada di daftar";
    }
  }
}

void HapusBarang() {
  // Pengaman agar tidak terjebak infinite loop jika daftar masih kosong
  if (ValidasiBarangGakSepi() == 0) {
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
      simpancsv(daftarbarang);
      break; // Keluar dari loop karena barang sudah ketemu & dihapus
    } else {
      cout << "Kode unik tidak ada di daftar barang! Silahkan coba lagi.\n";
    }
  }
}

void tampilbarang() {
  perbaruipromo();
  cout << fixed << setprecision(0);

  cout << "\n=================================================================="
          "==="
          "===================================================================="
          "==========\n";
  // Bagian Header Tabel
  cout << left << setw(5) << "No" << "| " << setw(11) << "Kode Unik" << "| "
       << setw(22) << "Nama Barang" << "| " << setw(14) << "Harga Beli" << "| "
       << setw(14) << "Harga Jual" << "| " << setw(22) << "Promo" << "| "
       << setw(15) << "Harga Promo" << "| " << setw(15) << "Masa Berlaku"
       << "| " << setw(13) << "jumlah stok";
  cout << "\n=================================================================="
          "==="
          "===================================================================="
          "==========\n";

  // nampilin barang
  int no = 1;
  for (int i = 0; i < daftarbarang.size(); i++) {

    string teksPromo = daftarbarang[i].namapromo + " (" +
                       to_string(daftarbarang[i].diskon) + "%)";
    string teksmasaberlaku =
        (daftarbarang[i].diskon > 0)
            ? to_string(sisahari(daftarbarang[i])) + " hari"
            : "-";
    string tekshbeli =
        "Rp " + to_string((long long)(daftarbarang[i].hargabeli + 0.5));
    string tekshjual =
        "Rp " + to_string((long long)(daftarbarang[i].hargajual + 0.5));
    string tekshpromo =
        "Rp " +
        to_string((long long)(daftarbarang[i].hargasetelahdiskon + 0.5));

    cout << left << setw(5) << no++ << "| " << setw(11)
         << daftarbarang[i].kodeunik << "| " << setw(22)
         << daftarbarang[i].namabarang << "| " << setw(14) << tekshbeli << "| "
         << setw(14) << tekshjual << "| " << setw(22) << teksPromo << "| "
         << setw(15) << tekshpromo << "| " << setw(15) << teksmasaberlaku
         << "| " << daftarbarang[i].jumlahstok << endl;
  }
  cout
      << "====================================================================="
         "==========="
         "===================================================================\n"
      << endl;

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
    cout << "\n\n!! PERINGATAN: DAFTAR BARANG DENGAN STOK KURANG DARI 5\n";
    cout << "\n================================================================"
            "====="
            "=================================================================="
            "============\n";
    cout << left << setw(5) << "No" << "| " << setw(11) << "Kode Unik" << "| "
         << setw(22) << "Nama Barang" << "| " << setw(14) << "Harga Beli"
         << "| " << setw(14) << "Harga Jual" << "| " << setw(22) << "Promo"
         << "| " << setw(15) << "Harga Promo" << "| " << setw(15)
         << "Masa Berlaku" << "| " << setw(13) << "jumlah stok";
    cout << "\n================================================================"
            "====="
            "=================================================================="
            "============\n";

    int noTipis = 1;
    for (int i = 0; i < daftarbarang.size(); i++) {
      if (daftarbarang[i].jumlahstok < 5) {

        string teksPromo = daftarbarang[i].namapromo + " (" +
                           to_string(daftarbarang[i].diskon) + "%)";
        string teksmasaberlaku =
            (daftarbarang[i].diskon > 0)
                ? to_string(sisahari(daftarbarang[i])) + " hari"
                : "-";
        string tekshbeli =
            "Rp " + to_string((long long)(daftarbarang[i].hargabeli + 0.5));
        string tekshjual =
            "Rp " + to_string((long long)(daftarbarang[i].hargajual + 0.5));
        string tekshpromo =
            "Rp " +
            to_string((long long)(daftarbarang[i].hargasetelahdiskon + 0.5));

        cout << left << setw(5) << noTipis++ << "| " << setw(11)
             << daftarbarang[i].kodeunik << "| " << setw(22)
             << daftarbarang[i].namabarang << "| " << setw(14) << tekshbeli
             << "| " << setw(14) << tekshjual << "| " << setw(22) << teksPromo
             << "| " << setw(15) << tekshpromo << "| " << setw(15)
             << teksmasaberlaku << "| " << daftarbarang[i].jumlahstok << endl;
      }
    }
    cout << "=================================================================="
            "==="
            "=================================================================="
            "============\n";

  } else if (daftarbarang.empty()) {
    cout << "\n==== Gudang kosong ======" << endl;
  } else {
    cout << "\n==== Semua stok aman diatas 5 ====" << endl;
  }
}
