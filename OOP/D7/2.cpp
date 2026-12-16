
// Bai tap 2: Quan ly sinh vien Cao dang / Dai hoc (ke thua + da hinh)

#include <iostream>
#include <string>
using namespace std;

class SinhVien {
protected:
    string maSV, hoTen, diaChi;
    int tongTinChi;
    float diemTB;

public:
    SinhVien() : tongTinChi(0), diemTB(0) {}
    virtual ~SinhVien() {}

    virtual void Nhap() {
        cout << "Ma so sinh vien: ";
        cin >> ws;
        getline(cin, maSV);
        cout << "Ho ten: ";
        getline(cin, hoTen);
        cout << "Dia chi: ";
        getline(cin, diaChi);
        cout << "Tong so tin chi: ";
        cin >> tongTinChi;
        cout << "Diem trung binh: ";
        cin >> diemTB;
    }

    virtual void Xuat() const {
        cout << "Ma so sinh vien: " << maSV << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "Dia chi: " << diaChi << endl;
        cout << "Tong so tin chi: " << tongTinChi << endl;
        cout << "Diem trung binh: " << diemTB << endl;
    }

    virtual bool TotNghiep() const = 0;
};

class SinhVienCaoDang : public SinhVien {
private:
    float diemThiTN;

public:
    SinhVienCaoDang() : diemThiTN(0) {}

    void Nhap() override {
        SinhVien::Nhap();
        cout << "Diem thi tot nghiep: ";
        cin >> diemThiTN;
    }

    void Xuat() const override {
        cout << "--- Sinh vien Cao dang ---" << endl;
        SinhVien::Xuat();
        cout << "Diem thi tot nghiep: " << diemThiTN << endl;
    }

    bool TotNghiep() const override {
        return tongTinChi >= 120 && diemTB >= 5 && diemThiTN >= 5;
    }
};

class SinhVienDaiHoc : public SinhVien {
private:
    string tenLuanVan;
    float diemLuanVan;

public:
    SinhVienDaiHoc() : diemLuanVan(0) {}

    void Nhap() override {
        SinhVien::Nhap();
        cout << "Ten luan van: ";
        cin >> ws;
        getline(cin, tenLuanVan);
        cout << "Diem luan van: ";
        cin >> diemLuanVan;
    }

    void Xuat() const override {
        cout << "--- Sinh vien Dai hoc ---" << endl;
        SinhVien::Xuat();
        cout << "Ten luan van: " << tenLuanVan << endl;
        cout << "Diem luan van: " << diemLuanVan << endl;
    }

    bool TotNghiep() const override {
        return tongTinChi >= 170 && diemTB >= 5 && diemLuanVan >= 5;
    }
};

int main() {
    SinhVien* ds[2];
    ds[0] = new SinhVienCaoDang();
    ds[1] = new SinhVienDaiHoc();

    cout << "=== Nhap sinh vien Cao dang ===" << endl;
    ds[0]->Nhap();
    cout << "=== Nhap sinh vien Dai hoc ===" << endl;
    ds[1]->Nhap();

    cout << endl << "=== Thong tin sinh vien ===" << endl;
    for (SinhVien* sv : ds) {
        sv->Xuat();
        cout << "=> " << (sv->TotNghiep() ? "Du" : "Khong du")
             << " dieu kien tot nghiep" << endl << endl;
    }

    for (SinhVien* sv : ds) delete sv;
    return 0;
}
