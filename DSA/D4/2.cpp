#include <iostream>
using namespace std;


struct NODE{
    int info;
    NODE *pNext;
};

struct Stack{
    NODE *top;
};

NODE *CreateNode(int x){
    NODE *p=new NODE;
    p->info=x;
    p->pNext=NULL;
    return p;
}

void CreateEmptyStack(Stack &s){
    s.top=NULL;
}

bool empty(const Stack &s){
    return s.top==NULL;
}

void push(Stack &s, int x){
    NODE *p=CreateNode(x);
    p->pNext=s.top;
    s.top=p;
}

void pop(Stack &s){
    if (empty(s)) return;
    NODE *p=s.top;
    s.top=s.top->pNext;
    delete p;
}

int top(const Stack &s){
    return s.top->info;
}

void Testing_Push_Pop_Top_Stack(Stack &s){
    CreateEmptyStack(s);
    bool firstOutput=true;
    int x;

    cout << "output: ";
    while (cin >> x && x!=-1){
        if (x==0){
            if (!empty(s)){
                if (!firstOutput) cout << ' ';
                cout << top(s);
                firstOutput=false;
                pop(s);
            }
        }
        else{
            push(s, x);
        }
    }

    cout << "\ntop: ";
    if (!empty(s)) cout << top(s);
}



int main() {
    Stack s;
	Testing_Push_Pop_Top_Stack(s);
    return 0;
}
