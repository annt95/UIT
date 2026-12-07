//
// Created by Uyên on 2/12/26.
//

#ifndef PHANSO_H
#define PHANSO_H

#include <iostream>
using namespace std;

class PhanSo {
    int tuSo;
    int mauSo;
    static unsigned int uscln(unsigned int a, unsigned int b);
public:
    PhanSo(int tuSo = 0, int mauSo = 1);
    void rutGon();

    int getTuSo() const;
    int getMauSo() const;

    PhanSo operator+(const PhanSo &p) const;
    PhanSo operator-(const PhanSo &p) const;
    PhanSo operator*(const PhanSo &p) const;
    PhanSo operator/(const PhanSo &p) const;
    bool operator==(const PhanSo &p) const;
    bool operator<(const PhanSo &p) const;

    friend istream &operator>>(istream &is, PhanSo &p);
    friend ostream &operator<<(ostream &os, const PhanSo &p);
};

#endif // PHANSO_H

