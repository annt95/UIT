#include <iostream>
using namespace std;

class cDaThuc {
private:
    int bac;          
    double* heSo;     

    void capPhat(int n);     
    void chuanHoaBac();      

public:
    cDaThuc();                                 
    cDaThuc(int n);                            
    cDaThuc(const cDaThuc& other);             
    ~cDaThuc();                                
    cDaThuc& operator=(const cDaThuc& other);  

    int getBac() const;                        
    bool setHeSo(int i, double giaTri);        

    void input();                              
    void output() const;                       
    double tinhGiaTri(double x) const;         
    cDaThuc cong(const cDaThuc& q) const;      
    cDaThuc tru(const cDaThuc& q) const;       
};

void cDaThuc::capPhat(int n) {
    delete[] heSo;                  
    bac = n;
    heSo = new double[bac + 1]();   
}

void cDaThuc::chuanHoaBac() {
    while (bac > 0 && heSo[bac] == 0)
        bac--;
}

cDaThuc::cDaThuc() : bac(0), heSo(nullptr) {
    capPhat(0);
}

cDaThuc::cDaThuc(int n) : bac(0), heSo(nullptr) {
    if (n < 0)
        n = 0;
    capPhat(n);
}

cDaThuc::cDaThuc(const cDaThuc& other) : bac(0), heSo(nullptr) {
    capPhat(other.bac);
    for (int i = 0; i <= bac; i++)
        heSo[i] = other.heSo[i];
}

cDaThuc::~cDaThuc() {
    delete[] heSo;
}

cDaThuc& cDaThuc::operator=(const cDaThuc& other) {
    if (this != &other) {         
        capPhat(other.bac);
        for (int i = 0; i <= bac; i++)
            heSo[i] = other.heSo[i];
    }
    return *this;
}

int cDaThuc::getBac() const {
    return bac;
}

bool cDaThuc::setHeSo(int i, double giaTri) {
    if (i < 0 || i > bac)
        return false;
    heSo[i] = giaTri;
    return true;
}

void cDaThuc::input() {
    int n = 0;
    cout << "  Nhap bac n (>= 0): ";
    cin >> n;
    while (n < 0 && cin) {          
        cout << "  Bac phai >= 0, nhap lai: ";
        cin >> n;
    }
    if (n < 0)
        n = 0;
    capPhat(n);
    for (int i = bac; i >= 0; i--) {
        cout << "  He so cua x^" << i << ": ";
        cin >> heSo[i];
    }
    chuanHoaBac();
}


void cDaThuc::output() const {
    bool daIn = false;                       
    for (int i = bac; i >= 0; i--) {
        double a = heSo[i];
        if (a == 0)
            continue;
        if (daIn)
            cout << (a < 0 ? " - " : " + ");  
        else if (a < 0)
            cout << "-";                      
        double triTuyetDoi = (a < 0) ? -a : a;
        if (triTuyetDoi != 1 || i == 0)
            cout << triTuyetDoi;              
        if (i > 0)
            cout << "x";
        if (i > 1)
            cout << "^" << i;
        daIn = true;
    }
    if (!daIn)
        cout << 0;                           
}

double cDaThuc::tinhGiaTri(double x) const {
    double kq = 0;
    double luyThua = 1;
    for (int i = 0; i <= bac; i++) {
        kq = kq + heSo[i] * luyThua;
        luyThua = luyThua * x;
    }
    return kq;
}

cDaThuc cDaThuc::cong(const cDaThuc& q) const {
    int n = (bac > q.bac) ? bac : q.bac;
    cDaThuc kq(n);                           
    for (int i = 0; i <= bac; i++)
        kq.heSo[i] = kq.heSo[i] + heSo[i];
    for (int i = 0; i <= q.bac; i++)
        kq.heSo[i] = kq.heSo[i] + q.heSo[i];
    kq.chuanHoaBac();
    return kq;
}

cDaThuc cDaThuc::tru(const cDaThuc& q) const {
    int n = (bac > q.bac) ? bac : q.bac;
    cDaThuc kq(n);
    for (int i = 0; i <= bac; i++)
        kq.heSo[i] = kq.heSo[i] + heSo[i];
    for (int i = 0; i <= q.bac; i++)
        kq.heSo[i] = kq.heSo[i] - q.heSo[i];
    kq.chuanHoaBac();
    return kq;
}

int main() {
    cout << "===== 1. Khoi tao da thuc bac 0 va bac n =====\n";
    cDaThuc p0;             
    cDaThuc p3(3);          
    p3.setHeSo(3, 2);       
    p3.setHeSo(1, -1);      
    p3.setHeSo(0, 5);       
    cout << "cDaThuc()               : ";
    p0.output();
    cout << "  (bac " << p0.getBac() << ")\n";
    cout << "cDaThuc(3) + gan he so  : ";
    p3.output();
    cout << "  (bac " << p3.getBac() << ")\n";

    cout << "\n===== 2. Nhap 2 da thuc =====\n";
    cDaThuc p, q;
    cout << "Da thuc P(x):\n";
    p.input();
    cout << "Da thuc Q(x):\n";
    q.input();

    cout << "\n===== 3. Xuat 2 da thuc =====\n";
    cout << "P(x) = ";
    p.output();
    cout << "\nQ(x) = ";
    q.output();
    cout << "\n";

    cout << "\n===== 4. Tinh gia tri da thuc khi biet x =====\n";
    double x = 0;
    cout << "Nhap x: ";
    cin >> x;
    cout << "P(" << x << ") = " << p.tinhGiaTri(x) << "\n";
    cout << "Q(" << x << ") = " << q.tinhGiaTri(x) << "\n";

    cout << "\n===== 5. Tong hai da thuc =====\n";
    cDaThuc tong = p.cong(q);
    cout << "P(x) + Q(x) = ";
    tong.output();
    cout << "  (bac " << tong.getBac() << ")\n";

    cout << "\n===== 6. Hieu hai da thuc =====\n";
    cDaThuc hieu = p.tru(q);
    cout << "P(x) - Q(x) = ";
    hieu.output();
    cout << "  (bac " << hieu.getBac() << ")\n";

    return 0;
}
