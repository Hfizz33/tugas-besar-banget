#include "login.hpp"
#include <iostream>
using namespace std;
int main(int argc, char *argv[]) {
  int pilihan;

  bukafile(daftarbarang);
  // berada di login.
  login();

  cout << "==============================================" << endl;
  cout << "=== SELAMAT DATANG DI MANAJEMEN STOK OKEO ====" << endl;
  cout << "==============================================" << endl;

  do {

    cout << "\n==============================================" << endl;
    cout << "silahkan pilih salah satu opsi di bawah ini:\n";
    cout << "----------------------------------------------" << endl;
    cout << "[1] Daftar barang                            |\n"
         << "[2] Laporan penjualan harian                 |\n"
         << "[3] Restock barang                           |\n"
         << "[4] Pemberian Promo                          |\n"
         << "[5] Hapus barang                             |\n"
         << "[6] Keluar program                           |\n";
    cout << "==============================================" << endl;
    cout << "[>] Pilih rentang angka diatas            : ";
    cin >> pilihan;
    cout << "==============================================\n" << endl;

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
      cout << "SILAHKAN PILIH SALAH SATU OPSI : " << endl;
      cout << "[1] Restock barang di gudang" << endl;
      cout << "[2] Tambah barang baru " << endl;
      cout << "-------------------------------" << endl;
      cout << "[>] Masukkan opsi           : ";
      cin >> pilihopsi;
      cout << "-------------------------------" << endl;
      if (pilihopsi == 1) {
        RestockBarang();
      } else if (pilihopsi == 2) {
        TambahBarang();
      }
      break;
    }
    case 4: {
      int kodeunik;
      cout << "masukkan kode unik pada barang: ";
      cin >> kodeunik;
      PemberianPromo(kodeunik);
      break;
    }
    case 5: {
      HapusBarang();
      break;
    }
    case 6: {
      cout << "Senang bekerja dengan anda, karyawan~\n";
      break;
    }

    default: {
      cout << "Opsi tidak valid!\n mengulangi daftar...\n";
    }
    }
  } while (!(pilihan == 6));

  return 0;
}
