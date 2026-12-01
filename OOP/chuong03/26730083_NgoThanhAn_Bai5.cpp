#include <iostream>
#include <cstdlib>   
#include <ctime>     
using namespace std;

class cArray {
private:
    int* a;   
    int n;   

    void capPhatVaChep(const int b[], int soPhanTu);   

public:
    cArray();                               
    cArray(int soPhanTu);                    
    cArray(const int b[], int soPhanTu);     
    cArray(const cArray& other);             
    ~cArray();                               
    cArray& operator=(const cArray& other);  

    void output() const;                 
    bool timAmLonNhat(int& kq) const;    
    int demX(int x) const;               
    bool isGiamDan() const;              
    void sapXepTang();                   
};

void cArray::capPhatVaChep(const int b[], int soPhanTu) {
    if (soPhanTu <= 0) {
        a = nullptr;
        n = 0;
        return;
    }
    n = soPhanTu;
    a = new int[n];
    for (int i = 0; i < n; i++)
        a[i] = b[i];
}

cArray::cArray() {
    a = nullptr;
    n = 0;
}

cArray::cArray(int soPhanTu) {
    if (soPhanTu <= 0) {        
        a = nullptr;
        n = 0;
        return;
    }
    n = soPhanTu;
    a = new int[n];
    for (int i = 0; i < n; i++)
        a[i] = rand() % 201 - 100;   
}

cArray::cArray(const int b[], int soPhanTu) {
    capPhatVaChep(b, soPhanTu);
}

cArray::cArray(const cArray& other) {
    capPhatVaChep(other.a, other.n);
}

cArray::~cArray() {
    delete[] a;     
}

cArray& cArray::operator=(const cArray& other) {
    if (this != &other) {       
        delete[] a;
        capPhatVaChep(other.a, other.n);
    }
    return *this;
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

bool cArray::timAmLonNhat(int& kq) const {
    bool timThay = false;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0 && (!timThay || a[i] > kq)) {
            kq = a[i];
            timThay = true;
        }
    }
    return timThay;
}

int cArray::demX(int x) const {
    int dem = 0;
    for (int i = 0; i < n; i++)
        if (a[i] == x)
            dem++;
    return dem;
}

bool cArray::isGiamDan() const {
    for (int i = 0; i < n - 1; i++)
        if (a[i] < a[i + 1])
            return false;
    return true;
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

    cout << "===== 1. Tao mang n so nguyen ngau nhien bang constructor =====\n";
    int n = 0;
    cout << "Nhap so phan tu n: ";
    cin >> n;
    while (n <= 0 && cin) {         
        cout << "n phai > 0, nhap lai: ";
        cin >> n;
    }
    cArray arr(n);

    cout << "\n===== 2. Xuat mang =====\n";
    arr.output();

    cout << "\n===== 3. Tim so am lon nhat =====\n";
    int amMax = 0;
    if (arr.timAmLonNhat(amMax))
        cout << "So am lon nhat: " << amMax << "\n";
    else
        cout << "Mang khong co so am\n";

    cout << "\n===== 4. Dem so lan xuat hien cua x =====\n";
    int x = 0;
    cout << "Nhap x: ";
    cin >> x;
    cout << "So " << x << " xuat hien " << arr.demX(x) << " lan\n";

    cout << "\n===== 5. Kiem tra mang giam dan =====\n";
    if (arr.isGiamDan())
        cout << "Mang giam dan\n";
    else
        cout << "Mang KHONG giam dan\n";

    cout << "\n===== 6. Sao chep mang (constructor sao chep va toan tu gan) =====\n";
    cArray banSao(arr);    
    cArray banGan;
    banGan = arr;          
    cout << "Ban sao (constructor sao chep): "; banSao.output();
    cout << "Ban gan (toan tu gan)         : "; banGan.output();

    cout << "\n===== 7. Sap xep tang dan =====\n";
    arr.sapXepTang();
    cout << "Mang sau khi sap xep : "; arr.output();
    cout << "Ban sao van giu nguyen: "; banSao.output();   

    cout << "\n===== 8. Truong hop dac biet: mang khong co so am, giam dan =====\n";
    int duLieu[] = {9, 7, 7, 3, 0};
    cArray dacBiet(duLieu, 5);
    cout << "Mang: "; dacBiet.output();
    if (dacBiet.timAmLonNhat(amMax))
        cout << "So am lon nhat: " << amMax << "\n";
    else
        cout << "Mang khong co so am\n";
    if (dacBiet.isGiamDan())
        cout << "Mang giam dan\n";
    else
        cout << "Mang KHONG giam dan\n";

    return 0;
}
