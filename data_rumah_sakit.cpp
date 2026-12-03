#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdio>
#include <cstdlib>
using namespace std;

enum Peran
{
    PASIEN,
    DOKTER,
    PERAWAT,
    ADMIN
};
enum Status
{
    MENUNGGU,
    DISETUJUI,
    DITOLAK,
    SELESAI
};

struct Akun
{
    string username, password;
    Peran peran;
};
struct Pengguna
{
    string nama;
    Peran peran;
};
struct Pasien
{
    string id, nama;
    int umur;
    string alamat, rekam, password;
};
struct Permintaan
{
    string pemohon;
    Peran peran;
    string idPasien, alasan;
    Status status;
};
struct Catatan
{
    string waktu, pengguna, aktivitas;
};

const char *NAMA_PERAN[] = {"pasien", "dokter", "perawat", "administrator"};
const size_t MIN_ALASAN = 10;

vector<Akun> daftarAkun = {
    {"dr.andi", "dokter123", DOKTER},
    {"ns.sari", "perawat123", PERAWAT},
    {"admin.budi", "admin123", ADMIN}};

vector<Pasien> daftarPasien;
vector<Permintaan> daftarPermintaan;
vector<Catatan> logAudit;

string waktuSekarang()
{
    char buf[20];
    time_t t = time(nullptr);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return buf;
}

string label(const Pengguna &u) { return u.nama + " (" + NAMA_PERAN[u.peran] + ")"; }

void catat(const string &pengguna, const string &aktivitas)
{
    logAudit.push_back({waktuSekarang(), pengguna, aktivitas});
}

string bacaBaris(const string &prompt)
{
    string s;
    cout << prompt;
    if (!getline(cin, s))
        exit(0);
    return s;
}

string bacaTeks(const string &prompt)
{
    for (;;)
    {
        string s = bacaBaris(prompt);
        if (s.find_first_not_of(" \t") != string::npos)
            return s;
        cout << "Masukan tidak boleh kosong.\n";
    }
}

int bacaPilihan(const string &prompt, int min, int max)
{
    string s = bacaBaris(prompt);
    if (s.empty() || s.size() > 3 || s.find_first_not_of("0123456789") != string::npos)
    {
        cout << "Input tidak valid! Masukkan angka.\n";
        return -1;
    }
    int n = atoi(s.c_str());
    if (n < min || n > max)
    {
        cout << "Input tidak valid! Pilihan di luar rentang.\n";
        return -1;
    }
    return n;
}

int bacaUmur()
{
    for (;;)
    {
        int n = bacaPilihan("Umur         : ", 0, 150);
        if (n != -1)
            return n;
    }
}

bool bacaYaTidak(const string &prompt)
{
    for (;;)
    {
        string s = bacaBaris(prompt + " (y/n): ");
        if (s == "y" || s == "Y")
            return true;
        if (s == "n" || s == "N")
            return false;
        cout << "Jawab y atau n.\n";
    }
}

Pasien *cariPasien(const string &id)
{
    for (Pasien &p : daftarPasien)
        if (p.id == id)
            return &p;
    return nullptr;
}

void tampilDetail(const Pasien &p)
{
    cout << "ID          : " << p.id << "\nNama        : " << p.nama
         << "\nUmur        : " << p.umur << "\nAlamat      : " << p.alamat
         << "\nRekam medis : " << p.rekam << "\n";
}

bool login(Pengguna &hasil)
{
    for (;;)
    {
        string user = bacaTeks("Username : ");
        string pass = bacaTeks("Password : ");
        for (const Akun &a : daftarAkun)
        {
            if (a.username == user && a.password == pass)
            {
                hasil = {user, a.peran};
                catat(label(hasil), "Login berhasil");
                return true;
            }
        }
        for (const Pasien &p : daftarPasien)
        {
            if (p.id == user && p.password == pass)
            {
                hasil = {user, PASIEN};
                catat(label(hasil), "Login berhasil");
                return true;
            }
        }
        catat(user, "Login gagal");
        cout << "Login gagal, coba lagi.\n";
        if (!bacaYaTidak("Coba lagi?"))
            return false;
    }
}

void sesiPasien(const Pengguna &u)
{
    Pasien *p = cariPasien(u.nama);
    cout << "Lihat(DataPasien) : True\n";
    tampilDetail(*p);
    catat(label(u), "Melihat data milik sendiri");
}

void inputData(const Pengguna &u)
{
    Pasien p;
    char buf[16];
    snprintf(buf, sizeof(buf), "P%03d", (int)daftarPasien.size() + 1);
    p.id = buf;
    p.nama = bacaTeks("Nama         : ");
    p.umur = bacaUmur();
    p.alamat = bacaTeks("Alamat       : ");
    p.rekam = bacaTeks("Rekam medis  : ");
    p.password = bacaTeks("Password pasien (untuk login pasien): ");
    daftarPasien.push_back(p);
    cout << "Pasien tersimpan. ID pasien (username login): " << p.id << "\n";
    catat(label(u), "Menginput data pasien baru " + p.id);
}

void lihatData(const Pengguna &u)
{
    if (daftarPasien.empty())
    {
        cout << "Belum ada data pasien.\n";
        return;
    }
    for (const Pasien &p : daftarPasien)
    {
        tampilDetail(p);
        cout << "----\n";
    }
    catat(label(u), "Melihat data semua pasien");
}

void perbaikiData(const Pengguna &u)
{
    if (daftarPasien.empty())
    {
        cout << "Belum ada data pasien.\n";
        return;
    }
    Pasien *p = cariPasien(bacaTeks("ID pasien yang diperbaiki: "));
    if (!p)
    {
        cout << "Pasien tidak ditemukan.\n";
        return;
    }
    tampilDetail(*p);
    cout << "Field: 1. Nama  2. Umur  3. Alamat  4. Rekam medis\n";
    int f = bacaPilihan("Pilih field: ", 1, 4);
    if (f == -1)
        return;
    if (f == 1)
        p->nama = bacaTeks("Nama baru: ");
    else if (f == 2)
        p->umur = bacaUmur();
    else if (f == 3)
        p->alamat = bacaTeks("Alamat baru: ");
    else
        p->rekam = bacaTeks("Rekam medis baru: ");
    cout << "Data diperbarui.\n";
    catat(label(u), "Memperbaiki data pasien " + p->id);
}

void konfirmasi(const Pengguna &u)
{
    bool ada = false;
    for (Permintaan &r : daftarPermintaan)
    {
        if (r.status != MENUNGGU)
            continue;
        ada = true;
        cout << "\nPemohon : " << r.pemohon << " (" << NAMA_PERAN[r.peran] << ")"
             << "\nPasien  : " << r.idPasien
             << "\nAlasan  : " << (r.alasan.empty() ? "-" : r.alasan) << "\n";
        bool ya = bacaYaTidak("Konfirmasi?");
        r.status = ya ? DISETUJUI : DITOLAK;
        catat(label(u), string(ya ? "Menyetujui" : "Menolak") + " akses " + r.pemohon + " ke " + r.idPasien);
    }
    if (!ada)
        cout << "Tidak ada permintaan yang menunggu.\n";
}

void tampilAuditLog(const Pengguna &u)
{
    cout << "=== AUDIT LOG ===\n";
    for (const Catatan &c : logAudit)
        cout << c.waktu << " | " << c.pengguna << " | " << c.aktivitas << "\n";
    catat(label(u), "Melihat audit log");
}

void menuAdmin(const Pengguna &u)
{
    for (;;)
    {
        cout << "\nTotal pasien: " << daftarPasien.size()
             << "\nPilih Menu:\n  1. Input data\n  2. Lihat data Pasien\n  3. Ubah/Perbaiki data"
             << "\n  4. Konfirmasi permintaan akses\n  5. Lihat audit log\n  0. Logout\n";
        int n = bacaPilihan("Pilihan: ", 0, 5);
        if (n == -1)
            continue;
        if (n == 0)
        {
            catat(label(u), "Logout");
            return;
        }
        if (n == 1)
            inputData(u);
        else if (n == 2)
            lihatData(u);
        else if (n == 3)
            perbaikiData(u);
        else if (n == 4)
            konfirmasi(u);
        else
            tampilAuditLog(u);
    }
}

void lihatDenganKonfirmasi(const Pengguna &u)
{
    if (daftarPasien.empty())
    {
        cout << "Belum ada data pasien.\n";
        return;
    }
    string id = bacaTeks("ID pasien: ");
    Pasien *p = cariPasien(id);
    if (!p)
    {
        cout << "Pasien tidak ditemukan.\n";
        return;
    }
    for (Permintaan &r : daftarPermintaan)
    {
        if (r.pemohon != u.nama || r.idPasien != id || r.status == SELESAI)
            continue;
        if (r.status == MENUNGGU)
        {
            cout << "Permintaan masih menunggu konfirmasi administrator.\n";
        }
        else if (r.status == DISETUJUI)
        {
            cout << "Lihat(DataPasien) : True\n";
            tampilDetail(*p);
            catat(label(u), "Melihat data pasien " + id + " (disetujui)");
            r.status = SELESAI;
        }
        else
        {
            cout << "Lihat(DataPasien) : False\nPermintaan ditolak administrator.\n";
            catat(label(u), "Akses ke pasien " + id + " ditolak");
            r.status = SELESAI;
        }
        return;
    }
    string alasan;
    if (u.peran == PERAWAT)
    {
        cout << "Mengusulkan Emergency. Minta izin pada administrator.\n";
        for (;;)
        {
            alasan = bacaTeks("Berikan alasan yang valid (min. 10 karakter): ");
            if (alasan.size() >= MIN_ALASAN)
                break;
            cout << "Alasan terlalu singkat.\n";
        }
    }
    daftarPermintaan.push_back({u.nama, u.peran, id, alasan, MENUNGGU});
    cout << "Permintaan dikirim ke administrator. Login lagi nanti untuk melihat hasilnya.\n";
    catat(label(u), "Mengajukan akses ke pasien " + id + (alasan.empty() ? "" : ", alasan: " + alasan));
}

void menuStaf(const Pengguna &u)
{
    for (;;)
    {
        cout << "\nPilih Menu:\n  1. "
             << (u.peran == PERAWAT ? "Usulkan Emergency Access (lihat data pasien)" : "Lihat data pasien")
             << "\n  0. Logout\n";
        int n = bacaPilihan("Pilihan: ", 0, 1);
        if (n == -1)
            continue;
        if (n == 0)
        {
            catat(label(u), "Logout");
            return;
        }
        lihatDenganKonfirmasi(u);
    }
}

int main()
{
    cout << "=== Simulasi Keamanan Informasi Data Pasien (data fiktif) ===\n";
    do
    {
        Pengguna u;
        if (!login(u))
            break;
        cout << "Login berhasil. Peran: " << NAMA_PERAN[u.peran] << "\n";
        if (u.peran == ADMIN)
            menuAdmin(u);
        else if (u.peran == PASIEN)
            sesiPasien(u);
        else
            menuStaf(u);
    } while (bacaYaTidak("\nLogin sebagai pengguna lain?"));
    cout << "Program selesai.\n";
    return 0;
}