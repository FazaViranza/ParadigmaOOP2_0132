//Sebuah bank digital bernama "Bank Gibran Jaya" sedang mengembangkan sistem otomatisasi akhir bulan untuk memproses biaya administrasi 
//pada berbagai jenis rekening nasabah. Saat ini, bank memiliki dua produk utama yaitu Rekening Syariah yang menerapkan prinsip bebas 
//biaya admin (saldo tetap utuh) dan Rekening Konvensional yang secara otomatis memotong saldo nasabah sebesar Rp 15.000 setiap bulannya. 
//Sistem ini dirancang menggunakan abstract base class bernama RekeningBank dengan pure virtual function potongAdmin, sehingga server 
//bank dapat memproses semua jenis rekening secara fleksibel hanya menggunakan pointer dari base class. Seiring perkembangan bisnis, 
//bank meluncurkan produk baru bernama Rekening Premium dengan aturan potongan yang dinamis berdasarkan jumlah saldo nasabah. Jika saldo 
//akhir bulan nasabah berada di atas Rp 10.000.000, maka nasabah tersebut dibebaskan dari biaya admin, namun jika saldonya di bawah atau 
//sama dengan Rp 10.000.000, maka sistem akan memotong saldo sebesar Rp 50.000. Anda diminta untuk membantu tim developer Bank Gibran Jaya 
//mengimplementasikan kelas baru ini ke dalam arsitektur sistem yang sudah ada.

#include <iostream>
#include <string>
using namespace std;

// Abstract Base Class
class RekeningBank {
protected:
    string namaNasabah;
    double saldo;

public:
    RekeningBank(string nama, double saldoAwal) {
        namaNasabah = nama;
        saldo = saldoAwal;
    }

    // Pure Virtual Function
    virtual void potongAdmin() = 0;

    void tampilkanSaldo() {
        cout << "Nasabah : " << namaNasabah << endl;
        cout << "Saldo   : Rp " << saldo << endl;
    }

    virtual ~RekeningBank() {}
};

// Rekening Syariah
class RekeningSyariah : public RekeningBank {
public:
    RekeningSyariah(string nama, double saldoAwal)
        : RekeningBank(nama, saldoAwal) {}

    void potongAdmin() override {
        cout << "Rekening Syariah bebas biaya admin." << endl;
    }
};

// Rekening Konvensional
class RekeningKonvensional : public RekeningBank {
public:
    RekeningKonvensional(string nama, double saldoAwal)
        : RekeningBank(nama, saldoAwal) {}

    void potongAdmin() override {
        saldo -= 15000;
        cout << "Biaya admin Rp 15.000 berhasil dipotong." << endl;
    }
};

// Rekening Premium
class RekeningPremium : public RekeningBank {
public:
    RekeningPremium(string nama, double saldoAwal)
        : RekeningBank(nama, saldoAwal) {}

    void potongAdmin() override {
        if (saldo > 10000000) {
            cout << "Saldo di atas Rp 10.000.000, bebas biaya admin." << endl;
        } else {
            saldo -= 50000;
            cout << "Biaya admin Rp 50.000 berhasil dipotong." << endl;
        }
    }
};

int main() {

    // Pointer base class
    RekeningBank* rekening1 = new RekeningSyariah("Faza", 5000000);
    RekeningBank* rekening2 = new RekeningKonvensional("Viranza", 7000000);
    RekeningBank* rekening3 = new RekeningPremium("Gibran", 9000000);
    RekeningBank* rekening4 = new RekeningPremium("Jaya", 15000000);

    cout << "=== Rekening Syariah ===" << endl;
    rekening1->potongAdmin();
    rekening1->tampilkanSaldo();

    cout << "\n=== Rekening Konvensional ===" << endl;
    rekening2->potongAdmin();
    rekening2->tampilkanSaldo();

    cout << "\n=== Rekening Premium 1 ===" << endl;
    rekening3->potongAdmin();
    rekening3->tampilkanSaldo();

    cout << "\n=== Rekening Premium 2 ===" << endl;
    rekening4->potongAdmin();
    rekening4->tampilkanSaldo();

    delete rekening1;
    delete rekening2;
    delete rekening3;
    delete rekening4;

    return 0;
}