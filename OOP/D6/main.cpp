//
// Created by Uyên on 2/12/26.
//

#include <iostream>
#include "PhanSo.h"
using namespace std;

int main() {
    PhanSo a, b;
    cout << "Nhap phan so thu nhat:\n";
    cin >> a;
    cout << "Nhap phan so thu hai:\n";
    cin >> b;

    cout << "a = " << a << ", b = " << b << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a - b = " << a - b << endl;
    cout << "a * b = " << a * b << endl;
    cout << "a / b = " << a / b << endl;

    if (a == b)
        cout << "a = b" << endl;
    else if (a < b)
        cout << "a < b" << endl;
    else
        cout << "a > b" << endl;

    return 0;
}

