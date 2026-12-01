#include <iostream>
#include <cstdlib>   
#include <ctime>     
using namespace std;

class cArray {
private:
    int* a;   
    int n;    

    void capPhat(int soPhanTu);   

public:
    cArray();                                
    cArray(const cArray& other);             
    ~cArray();                               
    cArray& operator=(const cArray& other);  

    void input();                       
    void output() const;                
    void taoNgauNhien(int soPhanTu);    
    int demX(int x) const;              
    bool isTangDan() const;             
    bool timLeNhoNhat(int& kq) const;   
    void sapXepTang();                  
};

void cArray::capPhat(int soPhanTu) {
    delete[] a;                 
    if (soPhanTu <= 0) {
        a = nullptr;
        n = 0;
    } else {
        n = soPhanTu;
        a = new int[n]();       
    }
}

cArray::cArray() : a(nullptr), n(0) {}

cArray::cArray(const cArray& other) : a(nullptr), n(0) {
    capPhat(other.n);
    for (int i = 0; i < n; i++)
        a[i] = other.a[i];
}

cArray::~cArray() {
    delete[] a;
}

cArray& cArray::operator=(const cArray& other) {
    if (this != &other) {       
        capPhat(other.n);
        for (int i = 0; i < n; i++)
            a[i] = other.a[i];
    }
    return *this;
}

void cArray::input() {
    int soPhanTu = 0;
    cout << "Nhap so phan tu n: ";
    cin >> soPhanTu;
    while (soPhanTu <= 0 && cin) {      
        cout << "n phai > 0, nhap lai: ";
        cin >> soPhanTu;
    }
    capPhat(soPhanTu);
    for (int i = 0; i < n; i++) {
        cout << "  a[" << i << "] = ";
        cin >> a[i];
    }
}

void cArray::output() const {
    if (n == 0) {
        cout << "(mang rong)\n";
        return;
    }
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << "\n";
}

void cArray::taoNgauNhien(int soPhanTu) {
    capPhat(soPhanTu);
    for (int i = 0; i < n; i++)
        a[i] = rand() % 201 - 100;
}

int cArray::demX(int x) const {
    int dem = 0;
    for (int i = 0; i < n; i++)
        if (a[i] == x)
            dem++;
    return dem;
}

bool cArray::isTangDan() const {
    for (int i = 0; i < n - 1; i++)
        if (a[i] > a[i + 1])
            return false;
    return true;
}

bool cArray::timLeNhoNhat(int& kq) const {
    bool timThay = false;
    for (int i = 0; i < n; i++) {
        if (a[i] % 2 != 0 && (!timThay || a[i] < kq)) {
            kq = a[i];
            timThay = true;
        }
    }
    return timThay;
}

void cArray::sapXepTang() {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[i]) {
                int tam = a[i];
                a[i] = a[j];
                a[j] = tam;
            }
}

int main() {
    srand((unsigned int)time(0));   

    cout << "===== 1. Nhap day so nguyen gom n phan tu =====\n";
    cArray arr;
    arr.input();

    cout << "\n===== 2. Xuat day so nguyen =====\n";
    arr.output();

    cout << "\n===== 3. Tao day gom n so nguyen ngau nhien =====\n";
    cArray ngauNhien;
    ngauNhien.taoNgauNhien(10);
    cout << "Day ngau nhien (n = 10): ";
    ngauNhien.output();

    cout << "\n===== 4. Dem so lan xuat hien cua x =====\n";
    int x = 0;
    cout << "Nhap x: ";
    cin >> x;
    cout << "So " << x << " xuat hien " << arr.demX(x) << " lan trong day vua nhap\n";

    cout << "\n===== 5. Kiem tra day tang dan =====\n";
    if (arr.isTangDan())
        cout << "Day vua nhap tang dan\n";
    else
        cout << "Day vua nhap KHONG tang dan\n";

    cout << "\n===== 6. Tim phan tu le nho nhat =====\n";
    int leMin = 0;
    if (arr.timLeNhoNhat(leMin))
        cout << "Phan tu le nho nhat: " << leMin << "\n";
    else
        cout << "Day khong co phan tu le\n";

    cout << "\n===== 7. Sap xep tang dan =====\n";
    cArray truocSapXep(arr);  
    arr.sapXepTang();
    cout << "Truoc khi sap xep: ";
    truocSapXep.output();
    cout << "Sau khi sap xep  : ";
    arr.output();
    if (arr.isTangDan())
        cout << "Kiem tra lai: day da tang dan\n";

    return 0;
}
