#include <iostream>
#include <string>
using namespace std;

#define Bunga 0.01

void menu();
void cekSaldo(int saldo);
void setorTunai(int &saldo);
void tarikTunai(int &saldo);
void gantiPassword(string &passLogin);

int main() {
    int saldo = 0;
    string pass, passLogin = "098765";
    char ulangLogin = 'Y';
    char lagi = 'Y';
    bool keluarProgram = false;
    
    do {
        cout << "\t\tLOGIN\n";
        cout << "Masukkan Password : ";
        cin >> pass;
        
        if (pass != passLogin) {
            cout << " Password Salah!\n";
            cout << "Coba lagi? (Y?N) : ";
            cin >> ulangLogin;
            continue;
        }
        
        do{
            menu();
            int kode;
            cout << "\nPilih menu : ";
            cin >> kode;
            
            switch (kode) {
                case 1: cekSaldo(saldo); break;
                case 2: tarikTunai(saldo); break;
                case 3: setorTunai(saldo); break;
                case 4: gantiPassword (passLogin); lagi = 'T';  break;
                case 5:
                    cout << "\nTERIMA KASIH TELAH MENGGUNAKAN ATM KAMI\n";
                lagi = 'T';
                keluarProgram = true;
                break;
            default:
                cout << "Menu tidak tersedia!\n";
            }
            
            if (kode != 4 && kode != 5) {
                cout << "Transaksi lagi? (Y/T) : ";
                cin >> lagi;
            }
            
        }while (lagi == 'Y' || lagi == 'y');
        
        if (keluarProgram) break;
        
        cout << "\nTERIMA KASIH TELAH MELAKUKAN TRANSAKSI\n";
        
        cout << "Keluar dari akun? (Y?N) : ";
        cin >> ulangLogin;
        
    } while (ulangLogin == 'Y' || ulangLogin == 'y');
    
    cout << "\nPROGRAM SELESAI\n";
    return 0;
}

void menu() {
    cout << "\n===== ATM BANK =====\n";
    cout << "1. Cek Saldo\n";
    cout << "2. Penarikan Tunai\n";
    cout << "3. Setor Tunai\n";
    cout << "4. Ganti Password\n";
    cout << "5. Exit";
}

void cekSaldo(int saldo) {
    cout << "Saldo Anda : Rp. " << saldo << endl;
}

void setorTunai(int &saldo) {
    int setor;
    cout << "Masukkan Jumlah Setor : Rp. ";
    cin >> setor;
    
    if (setor > 0) {
        saldo += setor + (setor * Bunga);
        cout << "Setor Tunai Berhasil\n";
    } else {
        cout << "Jumlah tidak valid!\n";
    }
    
    cout << "Saldo sekarang : Rp. " << saldo << endl;
}

void tarikTunai(int &saldo) {
    int pilihanNominal, pilihanPecahan;
    int nominal, pecahan, lembar;
    
    int nominalPilihan[2] = {500000, 1000000};
    int pecahanUang[2] = {50000, 100000};
    
    cout << "Pilih jumlah penarikan:\n";
    cout << "1. Rp. 500.000\n";
    cout << "2. Rp. 1.000.0000\n";
    cout << "3. Rp. Nominal bebas\n";
    cout << "Pilih : ";
    cin >> pilihanNominal;
    
    if (pilihanNominal == 1|| pilihanNominal == 2) {
        nominal = nominalPilihan[pilihanNominal -1];
    }
    else if (pilihanNominal == 3) {
        cout << "Masukkan nominal penarikan : Rp. ";
        cin >> nominal;
        
        if (nominal <= 0) {
            cout << "Nominal tidak valid!\n";
            return;
        }
    }    
     else {
         cout << "Pilihan tidak tersedia!\n";
         return;
     }
     
     cout << "\nPilih pecahan uang:\n";
     cout << "1. Rp. 50.000\n";
     cout << "2. Rp. 100.000\n";
     cout << "Pilih : ";
     cin >> pilihanPecahan;
     
     if (pilihanPecahan ==1 || pilihanPecahan == 2) {
         pecahan = pecahanUang[pilihanPecahan - 1];
     }
     else {
         cout << "Pilihan pecahan tidak tersedia!\n";
         return;
     }
     
     if (nominal % pecahan != 0) {
         cout << "Nominal tidak sesuai dengan pecahan yang dipilih!\n";
         return;
     }
     
     lembar = nominal / pecahan;
     
     if (saldo >= nominal) {
         saldo -= nominal;
         cout << "\nPenarikan berhasil!\n";
         cout << "Pecahan : Rp. " << pecahan << endl;
         cout << "Jumlah lembar : " << lembar << endl;
         cout << "Total penarikan : Rp. " << nominal << endl;
     } else {
         cout << "Saldo tidak cukup!\n";
     }     
     
     cout << "Sisa saldo : Rp. " << saldo << endl;
}    

void gantiPassword(string &passLogin) {
    string lama, baru1, baru2;
    
    cout << "Password Lama : ";
    cin >> lama;
    
    if (lama != passLogin) {
        cout << "Password lama salah\n";
    } else {
        cout << "Password Baru : ";
        cin >> baru1;
        cout << "Konfirmasi Password : ";
        cin >> baru2;
        
        if (baru1 == baru2) {
            passLogin = baru1;
            cout << "Password berhasil diganti!\n";
            cout << "Silakan login ulang.\n";
        } else {
            cout << "Konfirmasi tidak cocok!\n";
        }
    }
}