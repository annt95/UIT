#include <iostream>
#include <cmath>
using namespace std;

class DaThuc {
private:
    int n;
    double *heSo;

    void chuanHoa();
public:
    DaThuc();
    DaThuc(int bac);
    DaThuc(int bac, const double a[]);
    DaThuc(const DaThuc &other);
    DaThuc &operator=(const DaThuc &other);
    ~DaThuc();

    int LayBac() const;
    double LayHeSo(int mu) const;
    void GanHeSo(int mu, double giaTri);

    double TinhGiaTri(double x) const;

    DaThuc operator+(const DaThuc &other) const;
    DaThuc operator-(const DaThuc &other) const;

    friend istream &operator>>(istream &is, DaThuc &p);
    friend ostream &operator<<(ostream &os, const DaThuc &p);
};

DaThuc::DaThuc() : n(0), heSo(new double[1]) {
    heSo[0] = 0;
}

DaThuc::DaThuc(int bac) {
    n = bac < 0 ? 0 : bac;
    heSo = new double[n + 1];
    for (int i = 0; i <= n; i++)
        heSo[i] = 0;
}

DaThuc::DaThuc(int bac, const double a[]) {
    n = bac < 0 ? 0 : bac;
    heSo = new double[n + 1];
    for (int i = 0; i <= n; i++)
        heSo[n - i] = a[i];
}

DaThuc::DaThuc(const DaThuc &other) : n(other.n), heSo(new double[other.n + 1]) {
    for (int i = 0; i <= n; i++)
        heSo[i] = other.heSo[i];
}

DaThuc &DaThuc::operator=(const DaThuc &other) {
    if (this != &other) {
        double *moi = new double[other.n + 1];
        for (int i = 0; i <= other.n; i++)
            moi[i] = other.heSo[i];
        delete[] heSo;
        heSo = moi;
        n = other.n;
    }
    return *this;
}

DaThuc::~DaThuc() {
    delete[] heSo;
}

void DaThuc::chuanHoa() {
    while (n > 0 && heSo[n] == 0)
        n--;
}

int DaThuc::LayBac() const { return n; }

double DaThuc::LayHeSo(int mu) const {
    if (mu < 0 || mu > n) return 0;
    return heSo[mu];
}

void DaThuc::GanHeSo(int mu, double giaTri) {
    if (mu < 0) return;
    if (mu > n) {
        double *moi = new double[mu + 1];
        for (int i = 0; i <= mu; i++)
            moi[i] = i <= n ? heSo[i] : 0;
        delete[] heSo;
        heSo = moi;
        n = mu;
    }
    heSo[mu] = giaTri;
    chuanHoa();
}

double DaThuc::TinhGiaTri(double x) const {
    double kq = 0;
    for (int i = n; i >= 0; i--)
        kq = kq * x + heSo[i];
    return kq;
}

DaThuc DaThuc::operator+(const DaThuc &other) const {
    int bacMax = n > other.n ? n : other.n;
    DaThuc kq(bacMax);
    for (int i = 0; i <= bacMax; i++)
        kq.heSo[i] = LayHeSo(i) + other.LayHeSo(i);
    kq.chuanHoa();
    return kq;
}

DaThuc DaThuc::operator-(const DaThuc &other) const {
    int bacMax = n > other.n ? n : other.n;
    DaThuc kq(bacMax);
    for (int i = 0; i <= bacMax; i++)
        kq.heSo[i] = LayHeSo(i) - other.LayHeSo(i);
    kq.chuanHoa();
    return kq;
}

istream &operator>>(istream &is, DaThuc &p) {
    int bac;
    do {
        cout << "Nhap bac cua da thuc (>= 0): ";
        is >> bac;
    } while (bac < 0);

    DaThuc tam(bac);
    for (int i = bac; i >= 0; i--) {
        cout << "  He so cua x^" << i << ": ";
        is >> tam.heSo[i];
    }
    tam.chuanHoa();
    p = tam;
    return is;
}

ostream &operator<<(ostream &os, const DaThuc &p) {
    bool dau = true;
    for (int i = p.n; i >= 0; i--) {
        double a = p.heSo[i];
        if (a == 0) continue;

        if (dau) {
            if (a < 0) os << "-";
        } else {
            os << (a < 0 ? " - " : " + ");
        }
        double tri = fabs(a);

        if (tri != 1 || i == 0) os << tri;
        if (i >= 1) os << "x";
        if (i >= 2) os << "^" << i;
        dau = false;
    }
    if (dau) os << 0;
    return os;
}

int main() {
    DaThuc p0;
    cout << "Da thuc bac 0 mac dinh: P0(x) = " << p0
         << " (bac " << p0.LayBac() << ")" << endl;

    double a[] = {2, 0, -3, 5};
    DaThuc mau(3, a);
    cout << "Da thuc khoi tao tu mang: Q(x) = " << mau
         << " (bac " << mau.LayBac() << ")" << endl;
    cout << "Q(2) = " << mau.TinhGiaTri(2) << endl;

    DaThuc p, q;
    cout << "\nNhap da thuc P:\n";
    cin >> p;
    cout << "Nhap da thuc R:\n";
    cin >> q;

    cout << "\nP(x) = " << p << endl;
    cout << "R(x) = " << q << endl;
    cout << "P + R = " << p + q << endl;
    cout << "P - R = " << p - q << endl;

    double x;
    cout << "\nNhap gia tri x: ";
    cin >> x;
    cout << "P(" << x << ") = " << p.TinhGiaTri(x) << endl;
    cout << "R(" << x << ") = " << q.TinhGiaTri(x) << endl;
    cout << "(P + R)(" << x << ") = " << (p + q).TinhGiaTri(x) << endl;

    return 0;
}
