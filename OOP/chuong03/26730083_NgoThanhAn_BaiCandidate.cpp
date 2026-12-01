#define _CRT_SECURE_NO_WARNINGS   
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

class cCandidate {
private:
    string maSo;
    string hoTen;
    bool gioiTinh;  
    int namSinh;
    float dtb;      

public:
    cCandidate();                                    
    cCandidate(const string& ma, const string& ten,
               bool laNam, int nam, float diem);     
    cCandidate(const cCandidate& c);                 
    ~cCandidate();                                   

    void input();            
    void output() const;     
    int getTuoi() const;     

    friend istream& operator>>(istream& is, cCandidate& c);
    friend ostream& operator<<(ostream& os, const cCandidate& c);
};


cCandidate::cCandidate() : maSo(""), hoTen(""), gioiTinh(true), namSinh(2000), dtb(0) {}

cCandidate::cCandidate(const string& ma, const string& ten, bool laNam, int nam, float diem)
    : maSo(ma), hoTen(ten), gioiTinh(laNam), namSinh(nam), dtb(diem) {}

cCandidate::cCandidate(const cCandidate& c)
    : maSo(c.maSo), hoTen(c.hoTen), gioiTinh(c.gioiTinh), namSinh(c.namSinh), dtb(c.dtb) {}

cCandidate::~cCandidate() {}

istream& operator>>(istream& is, cCandidate& c) {
    cout << "Nhap ma so: ";
    is >> c.maSo;
    is.ignore(1000, '\n');      
    cout << "Nhap ho ten: ";
    getline(is, c.hoTen);
    cout << "Nhap gioi tinh (1: Nam, 0: Nu): ";
    int gt = 1;
    is >> gt;
    c.gioiTinh = (gt == 1);
    cout << "Nhap nam sinh: ";
    is >> c.namSinh;
    cout << "Nhap diem trung binh: ";
    is >> c.dtb;
    return is;
}
ostream& operator<<(ostream& os, const cCandidate& c) {
    os << "Ma so: " << c.maSo
       << " | Ho ten: " << c.hoTen
       << " | Gioi tinh: " << (c.gioiTinh ? "Nam" : "Nu")
       << " | Nam sinh: " << c.namSinh
       << " | DTB: " << c.dtb;
    return os;
}

void cCandidate::input() {
    cin >> *this;
}

void cCandidate::output() const {
    cout << *this << "\n";
}

int cCandidate::getTuoi() const {
    time_t bayGio = time(0);              
    tm* thoiGian = localtime(&bayGio);    
    int namHienTai = thoiGian->tm_year + 1900;  
    return namHienTai - namSinh;
}

int main() {
    cout << "===== 1. Tao lap thi sinh mac dinh =====\n";
    cCandidate c1;
    c1.output();

    cout << "\n===== 2. Tao lap thi sinh khi biet day du thong tin =====\n";
    cCandidate c2("TS001", "Nguyen Van An", true, 2005, 8.5f);
    c2.output();

    cout << "\n===== 3. Tao lap thi sinh tu thi sinh da co (constructor sao chep) =====\n";
    cCandidate c3(c2);
    c3.output();

    cout << "\n===== 4. Nhap thong tin thi sinh tu ban phim (input) =====\n";
    cCandidate c4;
    c4.input();

    cout << "\n===== 5. Xuat thong tin thi sinh ra man hinh (output) =====\n";
    c4.output();

    cout << "\n===== 6. Cho biet tuoi cua thi sinh =====\n";
    cout << "Tuoi cua thi sinh TS001: " << c2.getTuoi() << "\n";
    cout << "Tuoi cua thi sinh vua nhap: " << c4.getTuoi() << "\n";

    cout << "\n===== 7. Nhap / xuat bang operator>> va operator<< =====\n";
    cCandidate c5;
    cin >> c5;
    cout << "Thi sinh vua nhap: " << c5 << "\n";

    return 0;
}
