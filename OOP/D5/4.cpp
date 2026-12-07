//
// Created by Uyên on 7/12/26.
//
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

class MaTran {
private:
    int m;      // so dong
    int n;      // so cot
    int **a;    // mang 2 chieu cap phat dong

    void capPhat(int dong, int cot);
    void giaiPhong();
public:
    MaTran();
    MaTran(int dong, int cot);
    MaTran(const MaTran &other);
    MaTran &operator=(const MaTran &other);
    ~MaTran();

    int LaySoDong() const;
    int LaySoCot() const;
    bool CungKichThuoc(const MaTran &other) const;

    void TaoNgauNhien(int dong, int cot, int min = -9, int max = 9);
    void Nhap(int dong, int cot);
    void Nhap();
    void Xuat() const;

    MaTran operator+(const MaTran &other) const;
    MaTran operator-(const MaTran &other) const;

    friend istream &operator>>(istream &is, MaTran &mt);
    friend ostream &operator<<(ostream &os, const MaTran &mt);
};

// ---------------- Cap phat / giai phong ----------------
void MaTran::capPhat(int dong, int cot) {
    m = dong > 0 ? dong : 0;
    n = cot > 0 ? cot : 0;
    a = nullptr;
    if (m == 0 || n == 0) return;
    a = new int *[m];
    for (int i = 0; i < m; i++) {
        a[i] = new int[n];
        for (int j = 0; j < n; j++)
            a[i][j] = 0;
    }
}

void MaTran::giaiPhong() {
    if (a != nullptr) {
        for (int i = 0; i < m; i++)
            delete[] a[i];
        delete[] a;
    }
    a = nullptr;
    m = n = 0;
}

MaTran::MaTran() : m(0), n(0), a(nullptr) {}

MaTran::MaTran(int dong, int cot) {
    capPhat(dong, cot);
}

MaTran::MaTran(const MaTran &other) {
    capPhat(other.m, other.n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = other.a[i][j];
}

MaTran &MaTran::operator=(const MaTran &other) {
    if (this != &other) {
        giaiPhong();
        capPhat(other.m, other.n);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                a[i][j] = other.a[i][j];
    }
    return *this;
}

MaTran::~MaTran() {
    giaiPhong();
}

// ---------------- Truy xuat ----------------
int MaTran::LaySoDong() const { return m; }

int MaTran::LaySoCot() const { return n; }

bool MaTran::CungKichThuoc(const MaTran &other) const {
    return m == other.m && n == other.n;
}

// ---------------- Tao ngau nhien m dong, n cot ----------------
void MaTran::TaoNgauNhien(int dong, int cot, int min, int max) {
    giaiPhong();
    capPhat(dong, cot);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = min + rand() % (max - min + 1);
}

// ---------------- Nhap ma tran m dong, n cot ----------------
void MaTran::Nhap(int dong, int cot) {
    giaiPhong();
    capPhat(dong, cot);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            cout << "  a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
}

void MaTran::Nhap() {
    int dong, cot;
    do {
        cout << "  Nhap so dong m (> 0): ";
        cin >> dong;
    } while (dong <= 0);
    do {
        cout << "  Nhap so cot n (> 0): ";
        cin >> cot;
    } while (cot <= 0);
    Nhap(dong, cot);
}

void MaTran::Xuat() const {
    cout << *this;
}

// ---------------- Operator cong / tru ----------------
MaTran MaTran::operator+(const MaTran &other) const {
    if (!CungKichThuoc(other)) {
        cout << "Loi: hai ma tran khong cung kich thuoc, khong the cong!" << endl;
        return MaTran();
    }
    MaTran kq(m, n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            kq.a[i][j] = a[i][j] + other.a[i][j];
    return kq;
}

MaTran MaTran::operator-(const MaTran &other) const {
    if (!CungKichThuoc(other)) {
        cout << "Loi: hai ma tran khong cung kich thuoc, khong the tru!" << endl;
        return MaTran();
    }
    MaTran kq(m, n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            kq.a[i][j] = a[i][j] - other.a[i][j];
    return kq;
}

// ---------------- Operator >> << ----------------
istream &operator>>(istream &is, MaTran &mt) {
    mt.Nhap();
    return is;
}

ostream &operator<<(ostream &os, const MaTran &mt) {
    if (mt.m == 0 || mt.n == 0) {
        os << "  (ma tran rong)" << endl;
        return os;
    }
    for (int i = 0; i < mt.m; i++) {
        for (int j = 0; j < mt.n; j++)
            os << setw(5) << mt.a[i][j];
        os << endl;
    }
    return os;
}

// ---------------- Chuong trinh chinh ----------------
// Cho nguoi dung chon tao ma tran ngau nhien hoac nhap tay
void TaoMaTran(MaTran &mt, const char *ten, int dong, int cot) {
    int chon;
    do {
        cout << "\nTao ma tran " << ten << " (" << dong << "x" << cot << "):\n"
             << "  1. Ngau nhien\n"
             << "  2. Nhap tu ban phim\n"
             << "  Chon: ";
        cin >> chon;
    } while (chon != 1 && chon != 2);

    if (chon == 1)
        mt.TaoNgauNhien(dong, cot);
    else
        mt.Nhap(dong, cot);
}

int main() {
    srand((unsigned) time(nullptr));

    int m, n;
    do {
        cout << "Nhap so dong m (> 0): ";
        cin >> m;
    } while (m <= 0);
    do {
        cout << "Nhap so cot n (> 0): ";
        cin >> n;
    } while (n <= 0);

    MaTran A, B;
    TaoMaTran(A, "A", m, n);
    TaoMaTran(B, "B", m, n);

    cout << "\nMa tran A:\n" << A;
    cout << "\nMa tran B:\n" << B;
    cout << "\nA + B:\n" << A + B;
    cout << "\nA - B:\n" << A - B;

    return 0;
}
