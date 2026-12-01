#include <iostream>
#include <cstdlib>   
#include <ctime>     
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

    void input();            
    void output() const;     

    friend class arrPhanSo;  
};

class arrPhanSo {
private:
    cPhanSo* ds;   
    int n;         

    void capPhat(int soPhanTu);                              
    static bool nhoHon(const cPhanSo& p, const cPhanSo& q);  
    static bool laSoNguyenTo(int x);                          

public:
    arrPhanSo();                                   
    arrPhanSo(const arrPhanSo& other);             
    ~arrPhanSo();                                  
    arrPhanSo& operator=(const arrPhanSo& other);  

    void input();                      
    void output() const;               
    void taoNgauNhien(int soPhanTu);   
    bool timMax(cPhanSo& kq) const;    
    int demTuNguyenTo() const;         
    void sapXepTang();                 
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

cPhanSo::cPhanSo() : tu(0), mau(1) {}

cPhanSo::cPhanSo(int tuSo, int mauSo) : tu(tuSo), mau(mauSo) {
    if (mau == 0) {
        cout << "[Canh bao] Mau so bang 0 khong hop le -> tu dong gan mau = 1\n";
        mau = 1;
    }
    chuanHoa();
}

void cPhanSo::input() {
    cout << "  Nhap tu so: ";
    cin >> tu;
    cout << "  Nhap mau so: ";
    cin >> mau;
    while (mau == 0 && cin) {   
        cout << "  Mau so phai khac 0, nhap lai: ";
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


void arrPhanSo::capPhat(int soPhanTu) {
    delete[] ds;                
    if (soPhanTu <= 0) {
        ds = nullptr;
        n = 0;
    } else {
        n = soPhanTu;
        ds = new cPhanSo[n];    
    }
}

arrPhanSo::arrPhanSo() : ds(nullptr), n(0) {}

arrPhanSo::arrPhanSo(const arrPhanSo& other) : ds(nullptr), n(0) {
    capPhat(other.n);
    for (int i = 0; i < n; i++)
        ds[i] = other.ds[i];
}

arrPhanSo::~arrPhanSo() {
    delete[] ds;                
}

arrPhanSo& arrPhanSo::operator=(const arrPhanSo& other) {
    if (this != &other) {       
        capPhat(other.n);
        for (int i = 0; i < n; i++)
            ds[i] = other.ds[i];
    }
    return *this;
}

bool arrPhanSo::nhoHon(const cPhanSo& p, const cPhanSo& q) {
    return p.tu * q.mau < q.tu * p.mau;
}

bool arrPhanSo::laSoNguyenTo(int x) {
    if (x < 2)
        return false;
    for (int i = 2; i * i <= x; i++)
        if (x % i == 0)
            return false;
    return true;
}

void arrPhanSo::input() {
    int soPhanTu = 0;
    cout << "Nhap so phan so n: ";
    cin >> soPhanTu;
    while (soPhanTu <= 0 && cin) {
        cout << "n phai > 0, nhap lai: ";
        cin >> soPhanTu;
    }
    capPhat(soPhanTu);
    for (int i = 0; i < n; i++) {
        cout << "Phan so thu " << i + 1 << ":\n";
        ds[i].input();
    }
}

void arrPhanSo::output() const {
    if (n == 0) {
        cout << "(danh sach rong)\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        ds[i].output();
        cout << "   ";
    }
    cout << "\n";
}

void arrPhanSo::taoNgauNhien(int soPhanTu) {
    capPhat(soPhanTu);
    for (int i = 0; i < n; i++) {
        int t = rand() % 21 - 10;
        int m = rand() % 10 + 1;
        ds[i] = cPhanSo(t, m);
    }
}

bool arrPhanSo::timMax(cPhanSo& kq) const {
    if (n == 0)
        return false;
    kq = ds[0];
    for (int i = 1; i < n; i++)
        if (nhoHon(kq, ds[i]))
            kq = ds[i];
    return true;
}

int arrPhanSo::demTuNguyenTo() const {
    int dem = 0;
    for (int i = 0; i < n; i++)
        if (laSoNguyenTo(ds[i].tu))
            dem++;
    return dem;
}

void arrPhanSo::sapXepTang() {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (nhoHon(ds[j], ds[i])) {
                cPhanSo tam = ds[i];
                ds[i] = ds[j];
                ds[j] = tam;
            }
}

int main() {
    srand((unsigned int)time(0));   

    cout << "===== 1. Nhap cac phan so =====\n";
    arrPhanSo ds;
    ds.input();

    cout << "\n===== 2. Xuat danh sach phan so =====\n";
    ds.output();

    cout << "\n===== 3. Tao n phan so ngau nhien =====\n";
    arrPhanSo ngauNhien;
    ngauNhien.taoNgauNhien(6);
    cout << "6 phan so ngau nhien: ";
    ngauNhien.output();

    cout << "\n===== 4. Tim phan so co gia tri lon nhat =====\n";
    cPhanSo psMax;
    if (ds.timMax(psMax)) {
        cout << "Phan so lon nhat: ";
        psMax.output();
        cout << "\n";
    } else {
        cout << "Danh sach rong\n";
    }

    cout << "\n===== 5. Dem phan so co tu la so nguyen to =====\n";
    cout << "Co " << ds.demTuNguyenTo() << " phan so co tu la so nguyen to\n";

    cout << "\n===== 6. Sap xep cac phan so tang dan =====\n";
    arrPhanSo truocSapXep(ds);   
    ds.sapXepTang();
    cout << "Truoc khi sap xep: ";
    truocSapXep.output();
    cout << "Sau khi sap xep  : ";
    ds.output();

    return 0;
}
