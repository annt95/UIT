// Bai tap 3: Quan ly nhan vien Cong ty phan mem Hoan Cau (ke thua + da hinh)

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class NhanVien {
protected:
    string maNV, hoTen, soDienThoai, email;
    int tuoi;
    long long luongCoBan;

public:
    NhanVien() : tuoi(0), luongCoBan(0) {}
    virtual ~NhanVien() {}

    virtual void Nhap() {
        cout << "Ma nhan vien: ";
        cin >> ws;
        getline(cin, maNV);
        cout << "Ho ten: ";
        getline(cin, hoTen);
        cout << "Tuoi: ";
        cin >> tuoi;
        cout << "So dien thoai: ";
        cin >> ws;
        getline(cin, soDienThoai);
        cout << "Email: ";
        getline(cin, email);
        cout << "Luong co ban: ";
        cin >> luongCoBan;
    }

    virtual void Xuat() const {
        cout << "Ma NV: " << maNV << " | Ho ten: " << hoTen
             << " | Tuoi: " << tuoi << " | SDT: " << soDienThoai
             << " | Email: " << email << " | Luong co ban: " << luongCoBan;
    }

    virtual long long TinhLuong() const = 0;
};

class LapTrinhVien : public NhanVien {
private:
    int soGioOvertime;

public:
    LapTrinhVien() : soGioOvertime(0) {}

    void Nhap() override {
        NhanVien::Nhap();
        cout << "So gio overtime: ";
        cin >> soGioOvertime;
    }

    void Xuat() const override {
        cout << "[Lap trinh vien] ";
        NhanVien::Xuat();
        cout << " | Gio OT: " << soGioOvertime
             << " | Luong: " << TinhLuong() << endl;
    }

    long long TinhLuong() const override {
        return luongCoBan + soGioOvertime * 200000LL;
    }
};

class KiemChungVien : public NhanVien {
private:
    int soLoi;

public:
    KiemChungVien() : soLoi(0) {}

    void Nhap() override {
        NhanVien::Nhap();
        cout << "So loi phat hien duoc: ";
        cin >> soLoi;
    }

    void Xuat() const override {
        cout << "[Kiem chung vien] ";
        NhanVien::Xuat();
        cout << " | So loi: " << soLoi
             << " | Luong: " << TinhLuong() << endl;
    }

    long long TinhLuong() const override {
        return luongCoBan + soLoi * 50000LL;
    }
};

class CongTy {
private:
    vector<NhanVien*> ds;

public:
    ~CongTy() {
        for (NhanVien* nv : ds) delete nv;
    }

    void NhapDS() {
        int n;
        cout << "So luong nhan vien: ";
        cin >> n;
        for (int i = 0; i < n; i++) {
            int loai;
            cout << "\nNhan vien thu " << i + 1
                 << " (1: Lap trinh vien, 2: Kiem chung vien): ";
            cin >> loai;
            NhanVien* nv;
            if (loai == 1) nv = new LapTrinhVien();
            else nv = new KiemChungVien();
            nv->Nhap();
            ds.push_back(nv);
        }
    }

    void XuatDS() const {
        if (ds.empty()) {
            cout << "Danh sach rong." << endl;
            return;
        }
        for (NhanVien* nv : ds) nv->Xuat();
    }

    double LuongTrungBinh() const {
        if (ds.empty()) return 0;
        long long tong = 0;
        for (NhanVien* nv : ds) tong += nv->TinhLuong();
        return (double)tong / ds.size();
    }

    void XuatLuongThapHonTB() const {
        double tb = LuongTrungBinh();
        cout << "Luong trung binh: " << (long long)tb << endl;
        bool coNV = false;
        for (NhanVien* nv : ds) {
            if (nv->TinhLuong() < tb) {
                nv->Xuat();
                coNV = true;
            }
        }
        if (!coNV) cout << "Khong co nhan vien nao." << endl;
    }
};

int main() {
    CongTy ct;

    ct.NhapDS();

    cout << "\n=== Danh sach nhan vien ===" << endl;
    ct.XuatDS();

    cout << "\n=== Nhan vien co luong thap hon trung binh ===" << endl;
    ct.XuatLuongThapHonTB();

    return 0;
}

