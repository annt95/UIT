#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class cHocSinh {
private:
    string hoTen;
    float diemToan;
    float diemVan;

public:
    cHocSinh();                                          
    cHocSinh(const string& ten, float toan, float van);  

    void input();              
    void output() const;       
    float tinhDTB() const;     
    string xepLoai() const;   
};

cHocSinh::cHocSinh() : hoTen(""), diemToan(0), diemVan(0) {}

cHocSinh::cHocSinh(const string& ten, float toan, float van)
    : hoTen(ten), diemToan(toan), diemVan(van) {}

void cHocSinh::input() {
    cout << "Nhap ho ten: ";
    getline(cin, hoTen);
    cout << "Nhap diem toan: ";
    cin >> diemToan;
    cout << "Nhap diem van: ";
    cin >> diemVan;
}

float cHocSinh::tinhDTB() const {
    return (diemToan + diemVan) / 2;
}

string cHocSinh::xepLoai() const {
    float dtb = tinhDTB();
    if (dtb >= 8)
        return "Gioi";
    if (dtb >= 6.5)
        return "Kha";
    if (dtb >= 5)
        return "Trung binh";
    return "Yeu";
}

void cHocSinh::output() const {
    cout << "Ho ten: " << hoTen
         << " | Toan: " << diemToan
         << " | Van: " << diemVan
         << " | DTB: " << tinhDTB()
         << " | Xep loai: " << xepLoai() << "\n";
}

int main() {
    cout << fixed << setprecision(2);   

    cout << "===== 1. Nhap thong tin hoc sinh =====\n";
    cHocSinh hs;
    hs.input();

    cout << "\n===== 2. Tinh diem trung binh =====\n";
    cout << "Diem trung binh: " << hs.tinhDTB() << "\n";

    cout << "\n===== 3. Xep loai =====\n";
    cout << "Xep loai: " << hs.xepLoai() << "\n";

    cout << "\n===== 4. Xuat ket qua =====\n";
    hs.output();

    cout << "\n===== 5. Minh hoa 4 muc xep loai (constructor co tham so) =====\n";
    cHocSinh a("Hoc sinh A", 9, 8);      
    cHocSinh b("Hoc sinh B", 7, 6);      
    cHocSinh c("Hoc sinh C", 5, 5);      
    cHocSinh d("Hoc sinh D", 4, 5.5f);   
    a.output();
    b.output();
    c.output();
    d.output();

    return 0;
}
