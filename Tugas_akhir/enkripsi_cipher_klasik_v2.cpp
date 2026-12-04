#include <cstdlib>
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
void caesarEncrypt(char *text, int shift, char *hasil) {
  shift = ((shift % 26) + 26) % 26;
  char *p = text;  // pointer penelusur pesan asli
  char *h = hasil; // pointer penulis hasil
  while (*p != '\0') {
    char c = *p;
    if (isHurufBesar(c)) {
      *h = char((c - 'A' + shift) % 26 + 'A');
    } else if (isHurufKecil(c)) {
      *h = char((c - 'a' + shift) % 26 + 'a');
    } else {
      *h = c;
    }
    p++;
    h++;
  }
  *h = '\0';
}

// ROT13 Function
void rot13Encrypt(char *text, char *hasil) { caesarEncrypt(text, 13, hasil); }

// ATBASH Function
void atbashEncrypt(char *text, char *hasil) {
  char *p = text;
  char *h = hasil;
  while (*p != '\0') {
    char c = *p;
    if (isHurufBesar(c)) {
      *h = char('Z' - (c - 'A'));
    } else if (isHurufKecil(c)) {
      *h = char('z' - (c - 'a'));
    } else {
      *h = c;
    }
    p++;
    h++;
  }
  *h = '\0';
}

// AFFINE Function
int gcd(int a, int b) {
  if (b == 0)
    return a;
  return gcd(b, a % b);
}

bool isValidA(int a) { return gcd(a, 26) == 1; }

void affineEncrypt(char *text, int a, int b, char *hasil) {
  char *p = text;
  char *h = hasil;
  while (*p != '\0') {
    char c = *p;
    if (isHurufBesar(c)) {
      *h = char((a * (c - 'A') + b) % 26 + 'A');
    } else if (isHurufKecil(c)) {
      *h = char((a * (c - 'a') + b) % 26 + 'a');
    } else {
      *h = c;
    }
    p++;
    h++;
  }
  *h = '\0';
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
  system("clear");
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
  int *ptrPilihan = &pilihan;
  char pesan[MAX_LEN];
  char hasil[MAX_LEN];
  char *ptrPesan = pesan;
  char *ptrHasil = hasil;

  do {
    tampilkanMenu();

    cin >> *ptrPilihan;
    system("clear");
    if (cin.fail()) {
      cout << "\nInput tidak valid. Program dihentikan.\n";
      break;
    }
    cin.ignore(1000, '\n');

    if (*ptrPilihan == 0) {
      cout << "\nProgram selesai. Terima kasih!\n";
      break;
    }

    if (*ptrPilihan < 1 || *ptrPilihan > 6) {
      cout << "\nPilihan tidak valid! Coba lagi.\n";
      continue;
    }
    if (*ptrPilihan != 5 && *ptrPilihan != 6) {
      cout << "Masukkan pesan yang ingin dienkripsi: ";
      cin.getline(ptrPesan, MAX_LEN);
    }
    switch (*ptrPilihan) {
    case 1: { // Caesar Cipher
      int shift;
      int *ptrShift = &shift;
      cout << "Masukkan nilai shift (0-25): ";
      cin >> *ptrShift;
      caesarEncrypt(ptrPesan, *ptrShift, ptrHasil);
      cout << "\n[Caesar Cipher]\n";
      cout << "Pesan asli   : " << ptrPesan << endl;
      cout << "Pesan hasil  : " << ptrHasil << endl;
      SaveFunction(ptrPesan, ptrHasil);
      break;
    }
    case 2: { // Affine Cipher
      int a, b;
      int *ptrA = &a;
      int *ptrB = &b;
      do {
        cout << "Masukkan nilai a (koprima dgn 26, misal "
                "1,3,5,7,9,11,15,17,19,21,23,25): ";
        cin >> *ptrA;
        if (!isValidA(*ptrA)) {
          cout << "Nilai a tidak valid! a harus koprima dengan 26.\n";
        }
      } while (!isValidA(*ptrA));
      cout << "Masukkan nilai b (0-25): ";
      cin >> *ptrB;
      affineEncrypt(ptrPesan, *ptrA, *ptrB, ptrHasil);
      cout << "\n[Affine Cipher]\n";
      cout << "Pesan asli   : " << ptrPesan << endl;
      cout << "Pesan hasil  : " << ptrHasil << endl;
      SaveFunction(ptrPesan, ptrHasil);
      break;
    }
    case 3: { // ROT13 Cipher
      rot13Encrypt(ptrPesan, ptrHasil);
      cout << "\n[ROT13 Cipher]\n";
      cout << "Pesan asli   : " << ptrPesan << endl;
      cout << "Pesan hasil  : " << ptrHasil << endl;
      SaveFunction(ptrPesan, ptrHasil);
      break;
    }
    case 4: { // Atbash Cipher
      atbashEncrypt(ptrPesan, ptrHasil);
      cout << "\n[Atbash Cipher]\n";
      cout << "Pesan asli   : " << ptrPesan << endl;
      cout << "Pesan hasil  : " << ptrHasil << endl;
      SaveFunction(ptrPesan, ptrHasil);
      break;
    }
    case 5: {
      cout << "==========================HISTORY=============================";
      ReadFunction();
      break;
    }
    case 6: {
      char konfirmasi;
      char *ptrKonfirmasi = &konfirmasi;
      cout << "Yakin ingin menghapus semua riwayat? (y/n): ";
      cin >> *ptrKonfirmasi;
      cin.ignore(1000, '\n');
      if (*ptrKonfirmasi == 'y' || *ptrKonfirmasi == 'Y') {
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

  } while (*ptrPilihan != 0);

  return 0;
}