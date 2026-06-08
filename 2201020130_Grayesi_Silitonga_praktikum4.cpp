#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
using namespace std;

class SaldoTidakCukupException : public exception {
private:
    string pesan;
public:
    SaldoTidakCukupException(double saldoSaatIni, double jumlahDiminta) {
        pesan = "[ERROR] Saldo tidak mencukupi!\n"
                "        Saldo saat ini : Rp " + to_string((int)saldoSaatIni) + "\n"
                "        Jumlah diminta : Rp " + to_string((int)jumlahDiminta);
    }
    const char* what() const noexcept override {
        return pesan.c_str();
    }
};

class InputTidakValidException : public exception {
private:
    string pesan;
public:
    InputTidakValidException(const string& msg) {
        pesan = "[ERROR] Input tidak valid: " + msg;
    }
    const char* what() const noexcept override {
        return pesan.c_str();
    }
};

class JenisAkunException : public exception {
public:
    const char* what() const noexcept override {
        return "[ERROR] Jenis akun tidak dikenal! Pilih: Tabungan / Deposito / Investasi";
    }
};

class Akun {
protected:
    string nomorRekening;
    string namaPemilik;
    string nik;
    double saldo;
    string jenisTabungan;

public:
    Akun(string noRek, string nama, string nik, double saldo, string jenis) {
        if (noRek.empty())       throw InputTidakValidException("Nomor rekening tidak boleh kosong.");
        if (nama.empty())        throw InputTidakValidException("Nama pemilik tidak boleh kosong.");
        if (nik.length() != 16)  throw InputTidakValidException("NIK harus 16 digit.");
        if (saldo < 0)           throw InputTidakValidException("Saldo awal tidak boleh negatif.");

        this->nomorRekening = noRek;
        this->namaPemilik   = nama;
        this->nik           = nik;
        this->saldo         = saldo;
        this->jenisTabungan = jenis;
    }

    virtual double hitungProfit() const = 0;
    virtual string getJenis() const = 0;

    void tampilkanInfo() const {
        cout << "\n  +------------------------------------------+" << endl;
        cout << "  | INFORMASI AKUN                           |" << endl;
        cout << "  +------------------------------------------+" << endl;
        cout << "  | Jenis Akun      : " << left << setw(23) << getJenis() << "|" << endl;
        cout << "  | No. Rekening    : " << left << setw(23) << nomorRekening << "|" << endl;
        cout << "  | Nama Pemilik    : " << left << setw(23) << namaPemilik << "|" << endl;
        cout << "  | NIK             : " << left << setw(23) << nik << "|" << endl;
        cout << "  | Saldo           : Rp " << left << setw(20) << fixed << setprecision(0) << saldo << "|" << endl;
        cout << "  | Profit (1 thn)  : Rp " << left << setw(20) << fixed << setprecision(0) << hitungProfit() << "|" << endl;
        cout << "  +------------------------------------------+" << endl;
    }

    void tarikSaldo(double jumlah) {
        if (jumlah <= 0)    throw InputTidakValidException("Jumlah penarikan harus lebih dari 0.");
        if (jumlah > saldo) throw SaldoTidakCukupException(saldo, jumlah);
        saldo -= jumlah;
        cout << "  [OK] Penarikan Rp " << fixed << setprecision(0) << jumlah << " berhasil." << endl;
    }

    double getSaldo() const { return saldo; }
    string getNama()  const { return namaPemilik; }
    virtual ~Akun() {}
};

class Tabungan : public Akun {
public:
    Tabungan(string noRek, string nama, string nik, double saldo)
        : Akun(noRek, nama, nik, saldo, "Tabungan") {}

    double hitungProfit() const override {
        return saldo * 0.03;
    }

    string getJenis() const override { return "Tabungan"; }
};

class Deposito : public Akun {
private:
    int tenorBulan;
public:
    Deposito(string noRek, string nama, string nik, double saldo, int tenor)
        : Akun(noRek, nama, nik, saldo, "Deposito") {
        if (tenor <= 0 || tenor > 60)
            throw InputTidakValidException("Tenor deposito harus antara 1-60 bulan.");
        this->tenorBulan = tenor;
    }

    double hitungProfit() const override {
        return saldo * 0.06 * (tenorBulan / 12.0);
    }

    void tampilkanInfo() const {
        Akun::tampilkanInfo();
        cout << "  | Tenor           : " << left << setw(20) << (to_string(tenorBulan) + " bulan") << "  |" << endl;
        cout << "  +------------------------------------------+" << endl;
    }

    string getJenis() const override { return "Deposito"; }
};

class Investasi : public Akun {
private:
    string tingkatRisiko;
public:
    Investasi(string noRek, string nama, string nik, double saldo, string risiko)
        : Akun(noRek, nama, nik, saldo, "Investasi") {
        if (risiko != "Rendah" && risiko != "Sedang" && risiko != "Tinggi")
            throw InputTidakValidException("Risiko harus: Rendah / Sedang / Tinggi");
        this->tingkatRisiko = risiko;
    }

    double hitungProfit() const override {
        double rate = 0.08;
        if (tingkatRisiko == "Sedang") rate = 0.12;
        if (tingkatRisiko == "Tinggi") rate = 0.18;
        return saldo * rate;
    }

    string getJenis() const override { return "Investasi (" + tingkatRisiko + ")"; }
};

Akun* buatAkun(int pilihan, string noRek, string nama, string nik, double saldo) {
    if (pilihan == 1) {
        return new Tabungan(noRek, nama, nik, saldo);
    } else if (pilihan == 2) {
        int tenor;
        cout << "  Masukkan tenor deposito (bulan, 1-60): ";
        cin >> tenor;
        return new Deposito(noRek, nama, nik, saldo, tenor);
    } else if (pilihan == 3) {
        string risiko;
        cout << "  Tingkat risiko (Rendah/Sedang/Tinggi): ";
        cin >> risiko;
        return new Investasi(noRek, nama, nik, saldo, risiko);
    } else {
        throw JenisAkunException();
    }
}

int main() {
    cout << "\n  ============================================" << endl;
    cout << "       BANK DIGITAL - SISTEM AKUN NASABAH    " << endl;
    cout << "  ============================================" << endl;

    Akun* akun = nullptr;

    try {
        string noRek, nama, nik;
        double saldo;
        int pilihan;

        cout << "\n  [REGISTRASI AKUN BARU]" << endl;

        cout << "  Nomor Rekening (contoh: 1234567890): ";
        cin >> noRek;

        cin.ignore();
        cout << "  Nama Pemilik                       : ";
        getline(cin, nama);

        cout << "  NIK (16 digit)                     : ";
        cin >> nik;

        cout << "  Saldo Awal (Rp)                    : ";
        cin >> saldo;

        cout << "\n  Pilih Jenis Akun:" << endl;
        cout << "    1. Tabungan  (bunga 3%/tahun)" << endl;
        cout << "    2. Deposito  (bunga 6%/tahun, tergantung tenor)" << endl;
        cout << "    3. Investasi (return 8-18%/tahun, tergantung risiko)" << endl;
        cout << "  Pilihan (1/2/3): ";
        cin >> pilihan;

        akun = buatAkun(pilihan, noRek, nama, nik, saldo);
        akun->tampilkanInfo();

        char coba;
        cout << "\n  Ingin simulasi penarikan saldo? (y/n): ";
        cin >> coba;

        if (coba == 'y' || coba == 'Y') {
            double tarik;
            cout << "  Jumlah yang ingin ditarik (Rp): ";
            cin >> tarik;

            try {
                akun->tarikSaldo(tarik);
                cout << "  Saldo sekarang: Rp " << fixed << setprecision(0) << akun->getSaldo() << endl;
            } catch (const SaldoTidakCukupException& e) {
                cout << "\n  " << e.what() << endl;
            } catch (const InputTidakValidException& e) {
                cout << "\n  " << e.what() << endl;
            }
        }

    } catch (const InputTidakValidException& e) {
        cout << "\n  " << e.what() << endl;
    } catch (const JenisAkunException& e) {
        cout << "\n  " << e.what() << endl;
    } catch (const exception& e) {
        cout << "\n  [ERROR TIDAK TERDUGA] " << e.what() << endl;
    }

    if (akun != nullptr) delete akun;

    cout << "\n  ============================================" << endl;
    cout << "         Terima kasih telah menggunakan       " << endl;
    cout << "              Bank Digital Kami!              " << endl;
    cout << "  ============================================\n" << endl;

    return 0;
}