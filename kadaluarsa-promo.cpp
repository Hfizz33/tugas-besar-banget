#include "login.hpp"
#include <ctime>
using namespace std;

int sisahari(barang &x){
    int terpakai = (time(0) - x.promomulai) / 86400;
    return x.masaberlaku - terpakai;
}

bool promoaktif (barang &x){
    return x.diskon > 0 && sisahari(x) > 0;
}

void perbaruipromo(){
    bool adaperubahan = false;
    for (int i=0; i < daftarbarang.size(); i++){
        if (daftarbarang[i].diskon > 0 && !promoaktif(daftarbarang[i])){
            daftarbarang[i].namapromo = "Tidak ada promo";
            daftarbarang[i].diskon = 0;
            daftarbarang[i].hargasetelahdiskon = daftarbarang[i].hargajual;
            daftarbarang[i].masaberlaku = 0;
            daftarbarang[i].promomulai = 0;
            adaperubahan = true;
        }
    }
    if (adaperubahan) simpancsv(daftarbarang);
}