//
// Created by Uyên on 7/12/26.
//
#include <iostream>
#include <cmath>
using namespace std;

class SoPhuc {
    double thuc; // phan thuc
    double ao;   // phan ao
public:
    // Constructor khong explicit -> so thuc tu dong chuyen thanh so phuc (ao = 0)
    SoPhuc(double thuc = 0, double ao = 0) : thuc(thuc), ao(ao) {}

    double getThuc() const { return thuc; }
    double getAo() const { return ao; }
    void setThuc(double t) { thuc = t; }
    void setAo(double a) { ao = a; }

    double module() const { return sqrt(thuc * thuc + ao * ao); }
    SoPhuc lienHop() const { return SoPhuc(thuc, -ao); }
    bool laSoThuc() const { return ao == 0; }

    // Dung friend de ho tro ca truong hop so thuc dung truoc: 2 + z
    friend SoPhuc operator+(const SoPhuc &a, const SoPhuc &b);
    friend SoPhuc operator-(const SoPhuc &a, const SoPhuc &b);
    friend SoPhuc operator*(const SoPhuc &a, const SoPhuc &b);
    friend SoPhuc operator/(const SoPhuc &a, const SoPhuc &b);
    friend bool operator==(const SoPhuc &a, const SoPhuc &b);
    friend bool operator!=(const SoPhuc &a, const SoPhuc &b);

    friend ostream &operator<<(ostream &os, const SoPhuc &z);
    friend istream &operator>>(istream &is, SoPhuc &z);
};

// A + B = (a1 + b1, a2 + b2)
SoPhuc operator+(const SoPhuc &a, const SoPhuc &b) {
    return SoPhuc(a.thuc + b.thuc, a.ao + b.ao);
}

// A - B = (a1 - b1, a2 - b2)
SoPhuc operator-(const SoPhuc &a, const SoPhuc &b) {
    return SoPhuc(a.thuc - b.thuc, a.ao - b.ao);
}

// A * B = (a1*b1 - a2*b2, a1*b2 + a2*b1)
SoPhuc operator*(const SoPhuc &a, const SoPhuc &b) {
    return SoPhuc(a.thuc * b.thuc - a.ao * b.ao,
                  a.thuc * b.ao + a.ao * b.thuc);
}

// A / B = ((a1*b1 + a2*b2) / (b1^2 + b2^2), (b1*a2 - a1*b2) / (b1^2 + b2^2))
SoPhuc operator/(const SoPhuc &a, const SoPhuc &b) {
    double mau = b.thuc * b.thuc + b.ao * b.ao;
    if (mau == 0) {
        cout << "Loi: chia cho so phuc 0!" << endl;
        return a;
    }
    return SoPhuc((a.thuc * b.thuc + a.ao * b.ao) / mau,
                  (b.thuc * a.ao - a.thuc * b.ao) / mau);
}

bool operator==(const SoPhuc &a, const SoPhuc &b) {
    const double EPS = 1e-9;
    return fabs(a.thuc - b.thuc) < EPS && fabs(a.ao - b.ao) < EPS;
}

bool operator!=(const SoPhuc &a, const SoPhuc &b) {
    return !(a == b);
}

ostream &operator<<(ostream &os, const SoPhuc &z) {
    if (z.ao == 0)
        os << z.thuc;
    else if (z.thuc == 0)
        os << z.ao << "i";
    else if (z.ao > 0)
        os << z.thuc << " + " << z.ao << "i";
    else
        os << z.thuc << " - " << -z.ao << "i";
    return os;
}

istream &operator>>(istream &is, SoPhuc &z) {
    cout << "Nhap phan thuc: ";
    is >> z.thuc;
    cout << "Nhap phan ao: ";
    is >> z.ao;
    return is;
}

int main() {
    SoPhuc a, b;
    cout << "Nhap so phuc A:\n";
    cin >> a;
    cout << "Nhap so phuc B:\n";
    cin >> b;

    cout << "\nA = " << a << "\nB = " << b << endl;
    cout << "A + B = " << a + b << endl;
    cout << "A - B = " << a - b << endl;
    cout << "A * B = " << a * b << endl;
    cout << "A / B = " << a / b << endl;
    cout << "A == B ? " << (a == b ? "Dung" : "Sai") << endl;
    cout << "|A| = " << a.module() << ", lien hop cua A = " << a.lienHop() << endl;

    // So thuc duoc xem nhu so phuc dac biet (phan ao = 0)
    double x = 2;
    SoPhuc c = x;
    cout << "\nSo thuc x = " << x << " -> so phuc c = " << c << endl;
    cout << "x + A = " << x + a << endl;
    cout << "A * x = " << a * x << endl;
    cout << "x / A = " << x / a << endl;
    cout << "c == 2 ? " << (c == 2 ? "Dung" : "Sai") << endl;

    return 0;
}
