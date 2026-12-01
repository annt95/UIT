#include <iostream>
#include <iomanip>
using namespace std;

const double PI = 3.14159265358979;

class cDiem {
private:
    double x;   
    double y;

public:
    cDiem();                             
    cDiem(double hoanhDo, double tungDo);  

    void input();           
    void output() const;    
};

class cDuongTron {
private:
    cDiem tam;          // tâm đường tròn là một đối tượng cDiem
    double banKinh;

public:
    cDuongTron();                               
    cDuongTron(const cDiem& tamDT, double r);   

    void input();               
    void output() const;        
    double dienTich() const;    
    double chuVi() const;       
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
cDuongTron::cDuongTron() : tam(), banKinh(1) {}

cDuongTron::cDuongTron(const cDiem& tamDT, double r) : tam(tamDT), banKinh(r) {
    if (banKinh <= 0) {
        cout << "[Canh bao] Ban kinh phai > 0 -> tu dong gan ban kinh = 1\n";
        banKinh = 1;
    }
}

void cDuongTron::input() {
    cout << "Nhap toa do tam:\n";
    tam.input();
    cout << "Nhap ban kinh: ";
    cin >> banKinh;
    while (banKinh <= 0 && cin) {   
        cout << "Ban kinh phai > 0, nhap lai: ";
        cin >> banKinh;
    }
    if (banKinh <= 0)
        banKinh = 1;                
}

void cDuongTron::output() const {
    cout << "Duong tron tam ";
    tam.output();
    cout << ", ban kinh " << banKinh;
}

double cDuongTron::dienTich() const {
    return PI * banKinh * banKinh;
}

double cDuongTron::chuVi() const {
    return 2 * PI * banKinh;
}

int main() {
    cout << fixed << setprecision(2);   
    cout << "===== 1. Khoi tao duong tron (mac dinh va co tham so) =====\n";
    cDuongTron dt1;                      
    cDuongTron dt2(cDiem(1, 1), 2.5);    
    dt1.output(); cout << "\n";
    dt2.output(); cout << "\n";

    cout << "\n===== 2. Nhap duong tron tu ban phim =====\n";
    cDuongTron dt;
    dt.input();
    cout << "Vua nhap: "; dt.output(); cout << "\n";

    cout << "\n===== 3. Tinh dien tich =====\n";
    cout << "Dien tich S = PI * r^2 = " << dt.dienTich() << "\n";

    cout << "\n===== 4. Tinh chu vi =====\n";
    cout << "Chu vi C = 2 * PI * r = " << dt.chuVi() << "\n";

    return 0;
}
