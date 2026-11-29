#include "login.hpp"
#include <iostream>
using namespace std;
int main(int argc, char *argv[]) {
  int pilihan;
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
         << "pilih rentang angka diatas\n>>";
    cin >> pilihan;

    switch (pilihan) {
    case 1: {
      tampilbarang();
      break;
    }
    case 2: {
      // transaksi kasir
      break;
    }
    case 3: {
      int pilihopsi;
      cout << "silahkan pilih salah satu opsi:\n1.restock barang yang sudah "
              "ada.\n2.tambah barang baru\nmasukkan opsi: ";
      cin >> pilihopsi;
      if (pilihopsi == 1) {
        cout << "belum kelar coy\n";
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
      cout << "terimakasih telah menggunakan program kami";
      break;
    }
    default: {
      cout << "opsi tidak valid!\n menghentikan program...";
      return 0;
    }
    }
  } while (!(pilihan == 5));

  return 0;
}
