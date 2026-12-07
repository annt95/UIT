//
// Created by Uyên on 2/12/26.
//

#include "PhanSo.h"
#include <cstdlib>

unsigned int PhanSo::uscln(unsigned int a, unsigned int b) {
    unsigned int r;
    while (b != 0 && a != b) {
        r = a % b;
        a = b;
        b = r;
    }
    return a;
}

PhanSo::PhanSo(int tuSo, int mauSo) : tuSo(tuSo), mauSo(mauSo) {
    if (this->mauSo == 0) {
        this->mauSo = 1;
    } else if (this->mauSo < 0) {
        this->tuSo = -this->tuSo;
        this->mauSo = -this->mauSo;
    }
    rutGon();
}

void PhanSo::rutGon() {
    unsigned int uc = uscln(abs(tuSo), abs(mauSo));
    if (uc == 0) return;
    this->tuSo /= (int) uc;
    this->mauSo /= (int) uc;
}

int PhanSo::getTuSo() const { return tuSo; }

int PhanSo::getMauSo() const { return mauSo; }

PhanSo PhanSo::operator+(const PhanSo &p) const {
    return PhanSo(tuSo * p.mauSo + p.tuSo * mauSo, mauSo * p.mauSo);
}

PhanSo PhanSo::operator-(const PhanSo &p) const {
    return PhanSo(tuSo * p.mauSo - p.tuSo * mauSo, mauSo * p.mauSo);
}

PhanSo PhanSo::operator*(const PhanSo &p) const {
    return PhanSo(tuSo * p.tuSo, mauSo * p.mauSo);
}

PhanSo PhanSo::operator/(const PhanSo &p) const {
    if (p.tuSo == 0) {
        cout << "Loi: chia cho phan so 0!" << endl;
        return *this;
    }
    return PhanSo(tuSo * p.mauSo, mauSo * p.tuSo);
}

bool PhanSo::operator==(const PhanSo &p) const {
    return tuSo * p.mauSo == p.tuSo * mauSo;
}

bool PhanSo::operator<(const PhanSo &p) const {
    return tuSo * p.mauSo < p.tuSo * mauSo; // mauSo luon > 0
}

istream &operator>>(istream &is, PhanSo &p) {
    int t, m;
    cout << "Nhap tu so: ";
    is >> t;
    do {
        cout << "Nhap mau so (khac 0): ";
        is >> m;
    } while (m == 0);
    p = PhanSo(t, m);
    return is;
}

ostream &operator<<(ostream &os, const PhanSo &p) {
    if (p.mauSo == 1)
        os << p.tuSo;
    else
        os << p.tuSo << "/" << p.mauSo;
    return os;
}

