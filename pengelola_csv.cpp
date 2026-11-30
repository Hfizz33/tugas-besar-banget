#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include "login.hpp"
using namespace std;

// MENYALIN ISI FILE CSV KE VEKTOR ========================================
void bukafile(vector<barang> &daftarbarang){
    ifstream stok("Penyimpanan.csv");
    string baris;

    daftarbarang.clear();
    getline(stok, baris);
    while(getline(stok, baris)){
        stringstream ss(baris);
        string kode, nama, hbeli, hjual, promo, diskon, hpromo, jumlah;

        getline(ss, kode, ',');
        getline(ss, nama, ',');
        getline(ss, hbeli, ',');
        getline(ss, hjual, ',');
        getline(ss, promo, ',');
        getline(ss, diskon, ',');
        getline(ss, hpromo, ',');
        getline(ss, jumlah);
        
        barang isi;
        isi.kodeunik = stoi(kode);
        isi.namabarang = nama;
        isi.hargabeli = stof(hbeli);
        isi.hargajual = stof(hjual);
        isi.namapromo = promo;
        isi.diskon = stoi(diskon);
        isi.hargasetelahdiskon = stof(hpromo);
        isi.jumlahstok = stoi(jumlah);
        daftarbarang.push_back(isi);
    }
    
    stok.close();
}

// MENYIMPAN SETIAP PERUBAHAN ======================
void simpancsv(vector<barang> &daftarbarang){
    ofstream stok("Penyimpanan.csv");
    stok << "kodeunik,namabarang,hargabeli,hargajual,namapromo,diskon,hargapromo,jumlahstok\n";
    for (int i=0; i < daftarbarang.size(); i++){
       stok << daftarbarang[i].kodeunik << "," 
            << daftarbarang[i].namabarang << "," 
            << daftarbarang[i].hargabeli << "," 
            << daftarbarang[i].hargajual << "," 
            << daftarbarang[i].namapromo << ","
            << daftarbarang[i].diskon << "," 
            << daftarbarang[i].hargasetelahdiskon << "," 
            << daftarbarang[i].jumlahstok << "\n";
    }
}
