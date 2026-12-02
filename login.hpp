#pragma once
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

string shiftCipher(const string &teks, int shift);
void login();
void tampilbarang();
void TambahBarang();
void HapusBarang();
void RestockBarang();
void LaporanPenjualanHarian();
void PemberianPromo(int kodeunik);

extern vector<barang> daftarbarang;

// UNTUK MENGELOLA KE CSV
void bukafile(vector<barang> &daftarbarang);
void simpancsv(vector<barang> &daftarbarang);
