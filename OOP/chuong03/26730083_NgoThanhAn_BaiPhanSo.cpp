#include <iostream>
using namespace std;

class cPhanSo {
private:
    int tu;   
    int mau;

    static int ucln(int a, int b);   
    void chuanHoa();                 

public:
    cPhanSo();                      
    cPhanSo(int tuSo, int mauSo);    
    cPhanSo(int soNguyen);           

    void input();                    
    void output() const;             
    bool isZero() const;             

    cPhanSo tong(const cPhanSo& ps) const;     
    cPhanSo hieu(const cPhanSo& ps) const;     
    cPhanSo tich(const cPhanSo& ps) const;     
    cPhanSo thuong(const cPhanSo& ps) const;   
};

int cPhanSo::ucln(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int du = a % b;
        a = b;
        b = du;
    }
    return a;
}

void cPhanSo::chuanHoa() {
    if (mau < 0) {
        tu = -tu;
        mau = -mau;
    }
    int u = ucln(tu, mau);
    if (u > 1) {
        tu = tu / u;
        mau = mau / u;
    }
}

cPhanSo::cPhanSo() {
    tu = 0;
    mau = 1;
}

cPhanSo::cPhanSo(int tuSo, int mauSo) {
    if (mauSo == 0) {
        cout << "[Canh bao] Mau so bang 0 khong hop le -> tu dong gan mau = 1\n";
        mauSo = 1;
    }
    tu = tuSo;
    mau = mauSo;
    chuanHoa();
}

cPhanSo::cPhanSo(int soNguyen) {
    tu = soNguyen;
    mau = 1;
}

void cPhanSo::input() {
    cout << "Nhap tu so: ";
    cin >> tu;
    cout << "Nhap mau so: ";
    cin >> mau;
    while (mau == 0 && cin) {   
        cout << "Mau so phai khac 0, nhap lai: ";
        cin >> mau;
    }
    if (mau == 0)
        mau = 1;                
    chuanHoa();
}

void cPhanSo::output() const {
    if (mau == 1)
        cout << tu;
    else
        cout << tu << "/" << mau;
}

bool cPhanSo::isZero() const {
    return tu == 0;
}

cPhanSo cPhanSo::tong(const cPhanSo& ps) const {
    return cPhanSo(tu * ps.mau + ps.tu * mau, mau * ps.mau);
}

cPhanSo cPhanSo::hieu(const cPhanSo& ps) const {
    return cPhanSo(tu * ps.mau - ps.tu * mau, mau * ps.mau);
}

cPhanSo cPhanSo::tich(const cPhanSo& ps) const {
    return cPhanSo(tu * ps.tu, mau * ps.mau);
}

cPhanSo cPhanSo::thuong(const cPhanSo& ps) const {
    if (ps.isZero()) {
        cout << "[Loi] Khong the chia cho phan so 0 -> tra ve 0\n";
        return cPhanSo();
    }
    return cPhanSo(tu * ps.mau, mau * ps.tu);   
}

int main() {
    cout << "===== 1. Cac cach khoi tao phan so =====\n";
    cPhanSo ps1;          
    cPhanSo ps2(3, -6);   
    cPhanSo ps3(7);       
    cout << "cPhanSo()      = "; ps1.output(); cout << "\n";
    cout << "cPhanSo(3, -6) = "; ps2.output(); cout << "\n";
    cout << "cPhanSo(7)     = "; ps3.output(); cout << "\n";
    cout << "cPhanSo(2, 0)  : ";
    cPhanSo ps4(2, 0);    
    cout << "cPhanSo(2, 0)  = "; ps4.output(); cout << "\n";

    cout << "\n===== 2. Khoi tao phan so a tu tu, mau do nguoi dung nhap =====\n";
    int t = 0, m = 1;
    cout << "Nhap tu so cua a: ";
    cin >> t;
    cout << "Nhap mau so cua a: ";
    cin >> m;
    cPhanSo a(t, m);      
    cout << "a = "; a.output(); cout << "\n";

    cout << "\n===== 3. Nhap phan so b tu ban phim =====\n";
    cPhanSo b;
    b.input();            
    cout << "b = "; b.output(); cout << "\n";

    cout << "\n===== 4. Tong a + b =====\n";
    cPhanSo tong = a.tong(b);
    cout << "a + b = "; tong.output(); cout << "\n";

    cout << "\n===== 5. Hieu, tich, thuong =====\n";
    cout << "a - b = "; a.hieu(b).output(); cout << "\n";
    cout << "a * b = "; a.tich(b).output(); cout << "\n";
    if (b.isZero()) {
        cout << "a : b -> khong chia duoc vi b = 0\n";
    } else {
        cout << "a : b = "; a.thuong(b).output(); cout << "\n";
    }

    cout << "\n===== 6. Xu ly chia cho phan so 0 =====\n";
    cPhanSo kq = a.thuong(ps1);   
    cout << "a : 0 = "; kq.output(); cout << "\n";

    return 0;
}
