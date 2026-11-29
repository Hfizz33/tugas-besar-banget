#include <cctype> // Untuk isalpha, islower, isupper
#include <iostream>
#include <string>

using namespace std;
string shiftCipher(const string &teks, int shift) {
  string hasil = teks;

  // Normalisasi nilai shift biar selalu berada di rentang 0 - 25
  shift = (shift % 26 + 26) % 26;

  for (char &c : hasil) {
    if (isalpha(c)) {
      char base = islower(c) ? 'a' : 'A';
      // Hitung offset relatif, tambahkan lompatan, wrap-around dengan modulo 26
      c = base + (c - base + shift) % 26;
    }
    // Karakter non-alfabet (spasi, angka, tanda baca) dibiarkan utuh
  }

  return hasil;
}

// int percobaanlogin(int percobaan) {
//   percobaan++;
//   if (percobaan > 2) {
//     cout << "brain cell issue atau maling mas?\nmematikan program...";
//     return percobaan;
//   }
//   return percobaan;
// }

void login() {
  while (true) {
    string password = "ehqmrepjeqmhm"; // enkripsi jaman sekarang yang paling
                                       // relevan buat di hack
    string passinput;
    int percobaan = 0;

    cout << "masukkan password: ";
    cin >> passinput;

    passinput = shiftCipher(passinput, 4);

    if (passinput == password) {
      break;
    } else {
      cout << "password tidak valid!\n";
      // percobaanlogin(percobaan);
      // if (percobaanlogin(percobaan) > 2) {
      //   break;
      // }
    }
  }
}
