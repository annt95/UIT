#include <iostream>
using namespace std;

int func1(int);
int func1(float);
// void func1(int = 0, int); //sai o day: tham so co gia tri mac dinh phai nam cuoi danh sach
void func2(int, int = 0);
void func2(float);

int func1(int) { cout << "func1(int)" << endl; return 0; }
int func1(float) { cout << "func1(float)" << endl; return 0; }
void func2(int, int) { cout << "func2(int, int = 0)" << endl; }
void func2(float) { cout << "func2(float)" << endl; }

int main() {
    func1(1);
    func1(1.5f);
    func2(1);
    func2(1, 2);
    func2(1.5f);
    return 0;
}
