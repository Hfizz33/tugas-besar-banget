#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include "login.hpp"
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

// MENYALIN ISI FILE CSV KE VEKTOR ========================================
void bukafile(vector<vector<vector<barang>>> &daftarbarang){
    ifstream stok("penyimpanan.csv");
    string baris;

    while(getline(stok, baris)){
        stringstream ss(baris);
        string kode, nama, hbeli, hjual, promo, hpromo, jumlah;

        getline(ss, kode, ',');
        getline(ss, nama, ',');
        getline(ss, hbeli, ',');
        getline(ss, hjual, ',');
        getline(ss, promo, ',');
        getline(ss, hpromo, ',');
        getline(ss, jumlah);
        
        barang isi;
        isi.kodeunik = stoi(kode);
        isi.namabarang = nama;
        isi.hargabeli = stod(hbeli);
        isi.hargajual = stod(hjual);
        isi.namapromo = stod(promo);
        isi.hargasetelahdiskon = stod(hpromo);
        isi.jumlahstok = stoi(jumlah);
    }
    stok.close();
}

void simpancsv(vector<vector<vector<barang>>> &daftarbarang){
    ofstream stok("Penyimpanan.cpp");
    stok << "kodeunik,namabarang,hargabeli,hargajual,namapromo,diskon,hargapromo,jumlahstok\n";
    for (int i=0; i < daftarbarang.size(); i++){
       
    }
}

void tambah(){

}