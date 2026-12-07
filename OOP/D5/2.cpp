//
// Created by Uyên on 7/12/26.
//
#include <iostream>
#include <cstdlib>
using namespace std;

// ===================== Lop PhanSo (theo khai bao de bai) =====================
class PhanSo {
private:
    int tuso;
    int mauso;
public:
    PhanSo(int t = 0, int m = 1);
    PhanSo(const PhanSo &p);
    PhanSo &operator=(const PhanSo &p) = default; // can cho phep gan trong DSPhanSo
    int LayTu();
    int LayMau();
    void GanTu(int t);
    void GanMau(int m);
    void Nhap();
    void Xuat();
    bool operator>(PhanSo);
    PhanSo operator+(PhanSo);
    PhanSo operator-(PhanSo);
};

// Ham phu: uoc chung lon nhat, dung de rut gon
int UCLN(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

PhanSo::PhanSo(int t, int m) {
    tuso = t;
    mauso = 1;
    GanMau(m);
}

PhanSo::PhanSo(const PhanSo &p) {
    tuso = p.tuso;
    mauso = p.mauso;
}

int PhanSo::LayTu() { return tuso; }

int PhanSo::LayMau() { return mauso; }

void PhanSo::GanTu(int t) { tuso = t; }

// Mau phai khac 0 va luon duong
void PhanSo::GanMau(int m) {
    if (m == 0) return;
    if (m < 0) {
        tuso = -tuso;
        m = -m;
    }
    mauso = m;
}

void PhanSo::Nhap() {
    int t, m;
    cout << "  Nhap tu so: ";
    cin >> t;
    do {
        cout << "  Nhap mau so (khac 0): ";
        cin >> m;
    } while (m == 0);
    tuso = t;
    mauso = 1;
    GanMau(m);
}

void PhanSo::Xuat() {
    if (mauso == 1 || tuso == 0)
        cout << tuso;
    else
        cout << tuso << "/" << mauso;
}

// a. Toan tu > : a/b > c/d  <=>  a*d > c*b  (vi mau luon duong)
bool PhanSo::operator>(PhanSo p) {
    return (long long) tuso * p.mauso > (long long) p.tuso * mauso;
}

PhanSo PhanSo::operator+(PhanSo p) {
    int t = tuso * p.mauso + p.tuso * mauso;
    int m = mauso * p.mauso;
    int uc = UCLN(t, m);
    return PhanSo(t / uc, m / uc);
}

PhanSo PhanSo::operator-(PhanSo p) {
    int t = tuso * p.mauso - p.tuso * mauso;
    int m = mauso * p.mauso;
    int uc = UCLN(t, m);
    return PhanSo(t / uc, m / uc);
}

// ===================== b. Lop DSPhanSo =====================
class DSPhanSo {
private:
    PhanSo *ds;
    int n;
public:
    DSPhanSo();
    DSPhanSo(const DSPhanSo &other);
    DSPhanSo &operator=(const DSPhanSo &other);
    ~DSPhanSo();

    int LaySoLuong();
    void Nhap();
    void Xuat();
    PhanSo TimMax();
    PhanSo TinhTong();
};

DSPhanSo::DSPhanSo() : ds(nullptr), n(0) {}

DSPhanSo::DSPhanSo(const DSPhanSo &other) : ds(nullptr), n(other.n) {
    if (n > 0) {
        ds = new PhanSo[n];
        for (int i = 0; i < n; i++)
            ds[i] = other.ds[i];
    }
}

DSPhanSo &DSPhanSo::operator=(const DSPhanSo &other) {
    if (this != &other) {
        delete[] ds;
        n = other.n;
        ds = nullptr;
        if (n > 0) {
            ds = new PhanSo[n];
            for (int i = 0; i < n; i++)
                ds[i] = other.ds[i];
        }
    }
    return *this;
}

DSPhanSo::~DSPhanSo() {
    delete[] ds;
}

int DSPhanSo::LaySoLuong() { return n; }

// Nhap gia tri cho cac phan so trong mang
void DSPhanSo::Nhap() {
    int sl;
    do {
        cout << "Nhap so luong phan so n (n > 0): ";
        cin >> sl;
    } while (sl <= 0);

    delete[] ds;
    n = sl;
    ds = new PhanSo[n];
    for (int i = 0; i < n; i++) {
        cout << "Phan so thu " << i + 1 << ":\n";
        ds[i].Nhap();
    }
}

void DSPhanSo::Xuat() {
    for (int i = 0; i < n; i++) {
        ds[i].Xuat();
        if (i < n - 1) cout << ", ";
    }
    cout << endl;
}

// Tim phan so co gia tri lon nhat
PhanSo DSPhanSo::TimMax() {
    if (n == 0) return PhanSo();
    PhanSo max = ds[0];
    for (int i = 1; i < n; i++)
        if (ds[i] > max)
            max = ds[i];
    return max;
}

// Tinh tong cac phan so trong mang
PhanSo DSPhanSo::TinhTong() {
    PhanSo tong(0, 1);
    for (int i = 0; i < n; i++)
        tong = tong + ds[i];
    return tong;
}

// ===================== c. Chuong trinh chinh =====================
int main() {
    DSPhanSo ds;
    ds.Nhap();

    cout << "\nDanh sach phan so: ";
    ds.Xuat();

    cout << "Phan so lon nhat: ";
    ds.TimMax().Xuat();
    cout << endl;

    cout << "Tong cac phan so: ";
    ds.TinhTong().Xuat();
    cout << endl;

    return 0;
}
