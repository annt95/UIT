#include <iostream>
#include <string>
#include <vector>
using namespace std;

class NhanVien {
protected:
    string maNV;
    string hoTen;
    int tuoi;
    string sdt;
    string email;
    long long luongCB;
public:
    virtual ~NhanVien() = default;

    virtual void input() {
        cout << "Nhap ma nhan vien: ";
        getline(cin >> ws, maNV);
        cout << "Nhap ho ten: ";
        getline(cin >> ws, hoTen);
        cout << "Nhap tuoi: ";
        cin >> tuoi;
        cout << "Nhap so dien thoai: ";
        getline(cin >> ws, sdt);
        cout << "Nhap email: ";
        getline(cin >> ws, email);
        cout << "Nhap luong co ban: ";
        cin >> luongCB;
    }

    virtual void output() const {
        cout << "Ma NV: " << maNV
             << " | Ho ten: " << hoTen
             << " | Tuoi: " << tuoi
             << " | SDT: " << sdt
             << " | Email: " << email
             << " | Luong co ban: " << luongCB;
    }

    virtual long long tinhLuong() const = 0;
};

class LapTrinhVien : public NhanVien {
    int soGioOT;
public:
    void input() override {
        NhanVien::input();
        cout << "Nhap so gio overtime: ";
        cin >> soGioOT;
    }

    void output() const override {
        cout << "[Lap trinh vien] ";
        NhanVien::output();
        cout << " | So gio OT: " << soGioOT
             << " | Luong: " << tinhLuong() << endl;
    }

    long long tinhLuong() const override {
        return luongCB + soGioOT * 200000LL;
    }
};

class KiemChungVien : public NhanVien {
    int soLoi;
public:
    void input() override {
        NhanVien::input();
        cout << "Nhap so loi phat hien: ";
        cin >> soLoi;
    }

    void output() const override {
        cout << "[Kiem chung vien] ";
        NhanVien::output();
        cout << " | So loi: " << soLoi
             << " | Luong: " << tinhLuong() << endl;
    }

    long long tinhLuong() const override {
        return luongCB + soLoi * 50000LL;
    }
};

void nhapDanhSach(vector<NhanVien*> &ds) {
    int n;
    cout << "Nhap so luong nhan vien: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhan vien thu " << i + 1 << " ---\n";
        char loai;
        cout << "Chon loai (1: Lap trinh vien, 2: Kiem chung vien): ";
        cin >> loai;
        while (cin && loai != '1' && loai != '2') {
            cout << "Chi nhap 1 hoac 2: ";
            cin >> loai;
        }

        NhanVien *nv;
        if (loai == '1')
            nv = new LapTrinhVien();
        else
            nv = new KiemChungVien();
        nv->input();
        ds.push_back(nv);
    }
}

void xuatDanhSach(const vector<NhanVien*> &ds) {
    for (NhanVien *nv : ds)
        nv->output();
}

void lietKeLuongThapHonTB(const vector<NhanVien*> &ds) {
    if (ds.empty()) {
        cout << "Danh sach rong" << endl;
        return;
    }

    long long tong = 0;
    for (NhanVien *nv : ds)
        tong += nv->tinhLuong();
    double luongTB = static_cast<double>(tong) / ds.size();

    cout << "Luong trung binh: " << static_cast<long long>(luongTB) << endl;
    bool coNhanVien = false;
    for (NhanVien *nv : ds) {
        if (nv->tinhLuong() < luongTB) {
            nv->output();
            coNhanVien = true;
        }
    }
    if (!coNhanVien)
        cout << "Khong co nhan vien nao" << endl;
}

int main() {
    vector<NhanVien*> ds;
    nhapDanhSach(ds);

    cout << "\n--- Danh sach nhan vien ---\n";
    xuatDanhSach(ds);

    cout << "\n--- Nhan vien co luong thap hon trung binh ---\n";
    lietKeLuongThapHonTB(ds);

    for (NhanVien *nv : ds)
        delete nv;

    return 0;
}
