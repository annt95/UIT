#include <iostream>
#include <string>
using namespace std;

class SinhVien {
protected:
    string mssv;
    string hoTen;
    string diaChi;
    int tongTC;
    float diemTB;
public:
    void input() {
        cout << "Nhap MSSV: ";
        getline(cin >> ws, mssv);
        cout << "Nhap ho ten: ";
        getline(cin >> ws, hoTen);
        cout << "Nhap dia chi: ";
        getline(cin >> ws, diaChi);
        cout << "Nhap tong so tin chi: ";
        cin >> tongTC;
        cout << "Nhap diem trung binh: ";
        cin >> diemTB;
    }

    void output() {
        cout << "MSSV: " << mssv << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "Dia chi: " << diaChi << endl;
        cout << "Tong so tin chi: " << tongTC << endl;
        cout << "Diem trung binh: " << diemTB << endl;
    }
};

class SinhVienCaoDang : public SinhVien {
    float diemThiTN;
public:
    void input() {
        SinhVien::input();
        cout << "Nhap diem thi tot nghiep: ";
        cin >> diemThiTN;
    }

    void output() {
        SinhVien::output();
        cout << "Diem thi tot nghiep: " << diemThiTN << endl;
    }

    bool duDieuKienTotNghiep() {
        return tongTC >= 120 && diemTB >= 5 && diemThiTN >= 5;
    }
};

class SinhVienDaiHoc : public SinhVien {
    string tenLuanVan;
    float diemLuanVan;
public:
    void input() {
        SinhVien::input();
        cout << "Nhap ten luan van: ";
        getline(cin >> ws, tenLuanVan);
        cout << "Nhap diem luan van: ";
        cin >> diemLuanVan;
    }

    void output() {
        SinhVien::output();
        cout << "Ten luan van: " << tenLuanVan << endl;
        cout << "Diem luan van: " << diemLuanVan << endl;
    }

    bool duDieuKienTotNghiep() {
        return tongTC >= 170 && diemTB >= 5 && diemLuanVan >= 5;
    }
};

int main() {
    SinhVienCaoDang cd;
    SinhVienDaiHoc dh;

    cout << "--- Nhap sinh vien cao dang ---\n";
    cd.input();
    cout << "\n--- Nhap sinh vien dai hoc ---\n";
    dh.input();

    cout << "\n--- Xet tot nghiep ---\n";
    cout << "Sinh vien cao dang: "
         << (cd.duDieuKienTotNghiep() ? "Du" : "Khong du")
         << " dieu kien tot nghiep" << endl;
    cout << "Sinh vien dai hoc: "
         << (dh.duDieuKienTotNghiep() ? "Du" : "Khong du")
         << " dieu kien tot nghiep" << endl;

    cout << "\n--- Thong tin sinh vien cao dang ---\n";
    cd.output();
    cout << "\n--- Thong tin sinh vien dai hoc ---\n";
    dh.output();

    return 0;
}
