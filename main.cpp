#include "login.hpp"
#include <iostream>
using namespace std;
int main(int argc, char *argv[]) {
  int pilihan;

  bukafile(daftarbarang);
  // berada di login.
  login();

  cout << "==========================\n";
  cout << "===selamat datang kasir===\n";
  cout << "==========================\n";

  do {

    cout << "silahkan pilih salah satu opsi di bawah ini:\n"
         << "1. daftar barang\n"
         << "2. laporan penjualan harian\n"
         << "3. restock barang\n"
         << "4. Pemberian Promo\n"
         << "5. Hapus barang\n"
         << "6. keluar program\n"
         << "pilih rentang angka diatas\n>> ";
    cin >> pilihan;

    switch (pilihan) {
    case 1: {
      tampilbarang();
      break;
    }
    case 2: {
      LaporanPenjualanHarian();
      break;
    }
    case 3: {
      int pilihopsi;
      cout << "silahkan pilih salah satu opsi:\n1.restock barang yang sudah "
              "ada.\n2.tambah barang baru\nmasukkan opsi: ";
      cin >> pilihopsi;
      if (pilihopsi == 1) {
        RestockBarang();
      } else if (pilihopsi == 2) {
        TambahBarang();
      }
      break;
    }
    case 4: {
      // laporan penjualan
      break;
    }
    case 5: {
      HapusBarang();
      break;
    }
    case 6: {
      cout << "senang bekerja dengan anda, karyawan~";
      break;
    }

    default: {
      cout << "opsi tidak valid!\n mengulangi daftar...";
    }
    }
  } while (!(pilihan == 6));

  return 0;
}
