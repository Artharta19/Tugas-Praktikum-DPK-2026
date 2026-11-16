#include <fstream>
#include <iostream>
#include <string>
using namespace std;

#define RESET "\033[0m"
#define BLUE "\033[34m"
#define GREEN "\033[32m"
#define RED "\033[31m"

const int MAX_LEN = 200; // panjang maksimum pesan

bool isHurufBesar(char c) { return (c >= 'A' && c <= 'Z'); }
bool isHurufKecil(char c) { return (c >= 'a' && c <= 'z'); }

// Caesar Function
void caesarEncrypt(char text[], int shift, char hasil[]) {
  shift = ((shift % 26) + 26) % 26;
  int i = 0;
  while (text[i] != '\0') {
    char c = text[i];
    if (isHurufBesar(c)) {
      hasil[i] = char((c - 'A' + shift) % 26 + 'A');
    } else if (isHurufKecil(c)) {
      hasil[i] = char((c - 'a' + shift) % 26 + 'a');
    } else {
      hasil[i] = c;
    }
    i++;
  }
  hasil[i] = '\0';
}

// ROT13 Function
void rot13Encrypt(char text[], char hasil[]) { caesarEncrypt(text, 13, hasil); }

// ATBASH Function
void atbashEncrypt(char text[], char hasil[]) {
  int i = 0;
  while (text[i] != '\0') {
    char c = text[i];
    if (isHurufBesar(c)) {
      hasil[i] = char('Z' - (c - 'A'));
    } else if (isHurufKecil(c)) {
      hasil[i] = char('z' - (c - 'a'));
    } else {
      hasil[i] = c;
    }
    i++;
  }
  hasil[i] = '\0';
}

// AFFINE Function
int gcd(int a, int b) {
  if (b == 0)
    return a;
  return gcd(b, a % b);
}

bool isValidA(int a) { return gcd(a, 26) == 1; }

void affineEncrypt(char text[], int a, int b, char hasil[]) {
  int i = 0;
  while (text[i] != '\0') {
    char c = text[i];
    if (isHurufBesar(c)) {
      hasil[i] = char((a * (c - 'A') + b) % 26 + 'A');
    } else if (isHurufKecil(c)) {
      hasil[i] = char((a * (c - 'a') + b) % 26 + 'a');
    } else {
      hasil[i] = c;
    }
    i++;
  }
  hasil[i] = '\0';
}

void SaveFunction(string Doksli, string Timpa) {
  ofstream fout("Saved_Encryption.txt", ios::app | ios::out);
  fout << "\n" << Doksli << "\t\t" << Timpa << "\n";
  fout.close();
}

void ReadFunction() {
  ifstream fin("Saved_Encryption.txt");
  if (!fin) {
    cout << "\nBelum ada Riwayat Enkripsi. Silakan Enkripsi pesan terlebih "
            "dahulu";
    return;
  }
  string temp_line;
  while (getline(fin, temp_line)) {
    cout << temp_line << "\n";
  }
  fin.close();
}

// Menu Function
void tampilkanMenu() {
  cout << BLUE << "\n=======================================\n";
  cout << " SISTEM ENKRIPSI PESAN - CIPHER KLASIK \n";
  cout << BLUE << "=======================================\n";
  cout << RED << "1. Caesar Cipher\n";
  cout << GREEN << "2. Affine Cipher\n";
  cout << RED << "3. ROT13 Cipher\n";
  cout << GREEN << "4. Atbash Cipher\n";
  cout << GREEN << "5. Baca File Penyimpanan\n";
  cout << RED << "6. Hapus Histori File\n";
  cout << BLUE << "0. Keluar\n";
  cout << RESET << "=======================================\n";
  cout << "Pilih metode enkripsi: ";
}

// ===================================================================
// FUNGSI MAIN
// ===================================================================
int main() {
  int pilihan;
  char pesan[MAX_LEN];
  char hasil[MAX_LEN];

  do {
    tampilkanMenu();

    cin >> pilihan;

    if (cin.fail()) { // input bukan angka / input berakhir (EOF)
      cout << "\nInput tidak valid. Program dihentikan.\n";
      break;
    }
    cin.ignore(1000, '\n'); // bersihkan newline dari buffer input

    if (pilihan == 0) {
      cout << "\nProgram selesai. Terima kasih!\n";
      break;
    }

    if (pilihan < 1 || pilihan > 6) {
      cout << "\nPilihan tidak valid! Coba lagi.\n";
      continue;
    }
    if (pilihan != 5 && pilihan != 6) {
      cout << "Masukkan pesan yang ingin dienkripsi: ";
      cin.getline(pesan, MAX_LEN);
    }
    switch (pilihan) {
    case 1: { // Caesar Cipher
      int shift;
      cout << "Masukkan nilai shift (0-25): ";
      cin >> shift;
      caesarEncrypt(pesan, shift, hasil);
      cout << "\n[Caesar Cipher]\n";
      cout << "Pesan asli   : " << pesan << endl;
      cout << "Pesan hasil  : " << hasil << endl;
      SaveFunction(pesan, hasil);
      break;
    }
    case 2: { // Affine Cipher
      int a, b;
      do {
        cout << "Masukkan nilai a (koprima dgn 26, misal "
                "1,3,5,7,9,11,15,17,19,21,23,25): ";
        cin >> a;
        if (!isValidA(a)) {
          cout << "Nilai a tidak valid! a harus koprima dengan 26.\n";
        }
      } while (!isValidA(a));
      cout << "Masukkan nilai b (0-25): ";
      cin >> b;
      affineEncrypt(pesan, a, b, hasil);
      cout << "\n[Affine Cipher]\n";
      cout << "Pesan asli   : " << pesan << endl;
      cout << "Pesan hasil  : " << hasil << endl;
      SaveFunction(pesan, hasil);
      break;
    }
    case 3: { // ROT13 Cipher
      rot13Encrypt(pesan, hasil);
      cout << "\n[ROT13 Cipher]\n";
      cout << "Pesan asli   : " << pesan << endl;
      cout << "Pesan hasil  : " << hasil << endl;
      SaveFunction(pesan, hasil);
      break;
    }
    case 4: { // Atbash Cipher
      atbashEncrypt(pesan, hasil);
      cout << "\n[Atbash Cipher]\n";
      cout << "Pesan asli   : " << pesan << endl;
      cout << "Pesan hasil  : " << hasil << endl;
      SaveFunction(pesan, hasil);
      break;
    }
    case 5: {
      cout << "==========================HISTORY=============================";
      ReadFunction();
      break;
    }
    case 6: {
      char konfirmasi;
      cout << "Yakin ingin menghapus semua riwayat? (y/n): ";
      cin >> konfirmasi;
      cin.ignore(1000, '\n');
      if (konfirmasi == 'y' || konfirmasi == 'Y') {
        ofstream fout("Saved_Encryption.txt", ios::trunc);
        fout.close();
        cout << "\nSemua riwayat berhasil dihapus.\n";
      } else {
        cout << "\nDibatalkan.\n";
      }
      break;
    }
    }

    cout << "\nTekan Enter untuk kembali ke menu...";
    cin.clear();
    cin.ignore(1000, '\n');
    cin.get();

  } while (pilihan != 0);

  return 0;
}
