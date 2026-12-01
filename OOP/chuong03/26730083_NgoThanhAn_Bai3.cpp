#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

class cDiem {
private:
    double x;   
    double y;   

public:
    cDiem();                               
    cDiem(double hoanhDo, double tungDo);  

    void input();                              
    void output() const;                       
    double khoangCach(const cDiem& d) const;  
};

cDiem::cDiem() : x(0), y(0) {}

cDiem::cDiem(double hoanhDo, double tungDo) : x(hoanhDo), y(tungDo) {}

void cDiem::input() {
    cout << "  Nhap hoanh do x: ";
    cin >> x;
    cout << "  Nhap tung do y: ";
    cin >> y;
}

void cDiem::output() const {
    cout << "(" << x << ", " << y << ")";
}

double cDiem::khoangCach(const cDiem& d) const {
    double dx = x - d.x;
    double dy = y - d.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    cout << fixed << setprecision(2);   

    cout << "===== 1. Khoi tao diem (mac dinh va co tham so) =====\n";
    cDiem goc;         
    cDiem m(3, 4);
    cout << "O = "; goc.output(); cout << ", M = "; m.output(); cout << "\n";
    cout << "Khoang cach OM = " << goc.khoangCach(m) << "\n";

    cout << "\n===== 2. Nhap toa do 2 diem =====\n";
    cDiem a, b;
    cout << "Diem A:\n";
    a.input();
    cout << "Diem B:\n";
    b.input();
    cout << "A = "; a.output(); cout << ", B = "; b.output(); cout << "\n";

    cout << "\n===== 3. Tinh khoang cach giua 2 diem =====\n";
    cout << "Khoang cach AB = " << a.khoangCach(b) << "\n";

    return 0;
}
