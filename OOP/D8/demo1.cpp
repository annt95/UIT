//
// Created by Uyên on 23/12/26.
// Bài tập Đa hình: Quản lý lương nhân viên công ty ABC (theo sơ đồ lớp UML)
//

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// ================== NhanVien (lớp trừu tượng) ==================
class NhanVien {
private:
    string hoTen;
    int ngaySinh;          // dạng yyyymmdd, vd: 20000115
    double luongCB;
protected:
    double getLuongCB() const { return luongCB; }
public:
    NhanVien() : hoTen(""), ngaySinh(0), luongCB(0) {}
    virtual ~NhanVien() {}

    virtual void nhap() {
        cout << "  Ho ten: ";
        getline(cin >> ws, hoTen);
        cout << "  Ngay sinh (yyyymmdd): ";
        cin >> ngaySinh;
        cout << "  Luong co ban: ";
        cin >> luongCB;
    }

    virtual string loai() const = 0;
    virtual double tinhLuong() const = 0;     // + tinhLuong() : double (abstract)

    void xuat() const {
        cout << left << setw(6) << loai()
             << setw(25) << hoTen
             << setw(12) << ngaySinh
             << right << setw(15) << fixed << setprecision(0) << tinhLuong()
             << endl;
    }
};

// ================== NhanVienQL ==================
class NhanVienQL : public NhanVien {
private:
    float heSoCV;
    double thuong;
public:
    NhanVienQL() : heSoCV(0), thuong(0) {}
    void nhap() override {
        NhanVien::nhap();
        cout << "  He so chuc vu: ";
        cin >> heSoCV;
        cout << "  Thuong: ";
        cin >> thuong;
    }
    string loai() const override { return "QL"; }
    double tinhLuong() const override {
        return getLuongCB() * heSoCV + thuong;
    }
};

// ================== NhanVienSX ==================
class NhanVienSX : public NhanVien {
private:
    int soSanPham;
    static const double HE_SO_SP;
public:
    NhanVienSX() : soSanPham(0) {}
    void nhap() override {
        NhanVien::nhap();
        cout << "  So san pham: ";
        cin >> soSanPham;
    }
    string loai() const override { return "SX"; }
    double tinhLuong() const override {
        return getLuongCB() + soSanPham * HE_SO_SP;
    }
};
const double NhanVienSX::HE_SO_SP = 2000;

// ================== NhanVienVP ==================
class NhanVienVP : public NhanVien {
private:
    int soNgayLamViec;
    double troCap;
    static const double LUONG_NGAY;
public:
    NhanVienVP() : soNgayLamViec(0), troCap(0) {}
    void nhap() override {
        NhanVien::nhap();
        cout << "  So ngay lam viec: ";
        cin >> soNgayLamViec;
        cout << "  Tro cap: ";
        cin >> troCap;
    }
    string loai() const override { return "VP"; }
    double tinhLuong() const override {
        return getLuongCB() + soNgayLamViec * LUONG_NGAY + troCap;
    }
};
const double NhanVienVP::LUONG_NGAY = 200000;

// ================== main ==================
int main() {
    vector<NhanVien*> ds;
    int n;
    cout << "Nhap so luong nhan vien: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int chon;
        cout << "\nNhan vien thu " << i + 1 << " (1-QL, 2-SX, 3-VP): ";
        cin >> chon;
        NhanVien* nv = nullptr;
        switch (chon) {
            case 1: nv = new NhanVienQL(); break;
            case 2: nv = new NhanVienSX(); break;
            case 3: nv = new NhanVienVP(); break;
            default:
                cout << "  Lua chon khong hop le!\n";
                i--;
                continue;
        }
        nv->nhap();            // đa hình
        ds.push_back(nv);
    }

    cout << "\n" << left << setw(6) << "BP" << setw(25) << "Ho ten"
         << setw(12) << "Ngay sinh" << right << setw(15) << "Luong" << endl;
    cout << string(58, '-') << endl;

    double tong = 0;
    for (NhanVien* nv : ds) {
        nv->xuat();            // gọi tinhLuong() đa hình bên trong
        tong += nv->tinhLuong();
    }
    cout << string(58, '-') << endl;
    cout << "Tong luong: " << fixed << setprecision(0) << tong << endl;

    for (NhanVien* nv : ds) delete nv;
    return 0;
}
