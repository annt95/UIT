#include <iostream>
using namespace std;

class cDonThuc {
private:
    double heSo;   
    int soMu;      

public:
    cDonThuc();                   
    cDonThuc(double a, int b);     

    void input();                  
    void output() const;          

    double getHeSo() const;        
    int getSoMu() const;           
    void setHeSo(double a);        
    bool setSoMu(int b);           

    double tinhGiaTri(double x) const;          
    cDonThuc daoHam() const;                    
    bool isCungBac(const cDonThuc& d) const;    

    friend cDonThuc tong(const cDonThuc& d1, const cDonThuc& d2);
};

cDonThuc::cDonThuc() : heSo(0), soMu(0) {}
cDonThuc::cDonThuc(double a, int b) : heSo(a), soMu(b) {
    if (soMu < 0) {
        cout << "[Canh bao] So mu am khong hop le -> tu dong gan so mu = 0\n";
        soMu = 0;
    }
}

void cDonThuc::input() {
    cout << "  Nhap he so a: ";
    cin >> heSo;
    cout << "  Nhap so mu b (>= 0): ";
    cin >> soMu;
    while (soMu < 0 && cin) {  
        cout << "  So mu phai >= 0, nhap lai: ";
        cin >> soMu;
    }
    if (soMu < 0)
        soMu = 0;               
}

// Xuất gọn: 3x^2, -x, 2x, 5, 0 ...
void cDonThuc::output() const {
    if (heSo == 0) {            
        cout << 0;
        return;
    }
    if (soMu == 0) {           
        cout << heSo;
        return;
    }
    if (heSo == -1)
        cout << "-";            
    else if (heSo != 1)
        cout << heSo;           
    cout << "x";
    if (soMu > 1)
        cout << "^" << soMu;
}

double cDonThuc::getHeSo() const {
    return heSo;
}

int cDonThuc::getSoMu() const {
    return soMu;
}

void cDonThuc::setHeSo(double a) {
    heSo = a;
}

bool cDonThuc::setSoMu(int b) {
    if (b < 0)
        return false;
    soMu = b;
    return true;
}

double cDonThuc::tinhGiaTri(double x) const {
    double luyThua = 1;
    for (int i = 0; i < soMu; i++)
        luyThua = luyThua * x;
    return heSo * luyThua;
}

// Đạo hàm của hằng số (b = 0) bằng 0
cDonThuc cDonThuc::daoHam() const {
    if (soMu == 0)
        return cDonThuc();
    return cDonThuc(heSo * soMu, soMu - 1);
}

bool cDonThuc::isCungBac(const cDonThuc& d) const {
    return soMu == d.soMu;
}

cDonThuc tong(const cDonThuc& d1, const cDonThuc& d2) {
    if (d1.soMu != d2.soMu) {
        cout << "[Loi] Hai don thuc khong cung bac -> tra ve don thuc 0\n";
        return cDonThuc();
    }
    return cDonThuc(d1.heSo + d2.heSo, d1.soMu);
}

int main() {
    cout << "===== 1. Tao lap don thuc khi biet he so va so mu =====\n";
    cDonThuc d(3, 2);
    cout << "cDonThuc(3, 2) = ";
    d.output();
    cout << "\n";

    cout << "\n===== 2. Thay doi thong tin don thuc (get / set) =====\n";
    d.setHeSo(-1);
    d.setSoMu(5);
    cout << "Sau setHeSo(-1), setSoMu(5): d = ";
    d.output();
    cout << "  (he so " << d.getHeSo() << ", so mu " << d.getSoMu() << ")\n";
    if (!d.setSoMu(-2))
        cout << "setSoMu(-2) bi tu choi vi so mu am\n";

    cout << "\n===== 3. Nhap 2 don thuc =====\n";
    cDonThuc d1, d2;
    cout << "Don thuc d1:\n";
    d1.input();
    cout << "Don thuc d2:\n";
    d2.input();

    cout << "\n===== 4. Xuat 2 don thuc =====\n";
    cout << "d1 = ";
    d1.output();
    cout << "\nd2 = ";
    d2.output();
    cout << "\n";

    cout << "\n===== 5. Tinh gia tri don thuc khi biet x =====\n";
    double x = 0;
    cout << "Nhap x: ";
    cin >> x;
    cout << "d1(" << x << ") = " << d1.tinhGiaTri(x) << "\n";
    cout << "d2(" << x << ") = " << d2.tinhGiaTri(x) << "\n";

    cout << "\n===== 6. Dao ham cua don thuc =====\n";
    cout << "d1' = ";
    d1.daoHam().output();
    cout << "\nd2' = ";
    d2.daoHam().output();
    cout << "\n";

    cout << "\n===== 7. Tong 2 don thuc cung bac (ham ban) =====\n";
    if (d1.isCungBac(d2)) {
        cout << "d1 + d2 = ";
        tong(d1, d2).output();
        cout << "\n";
    } else {
        cout << "d1 va d2 khong cung bac nen khong cong thanh 1 don thuc duoc\n";
    }

    return 0;
}
