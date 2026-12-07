
#include <iostream>
#include <cmath>
using namespace std;
#define MAXN 100

struct NODE{
    float info;
    NODE *pNext;
};

NODE *CreateNode(float x){
    NODE *p=new NODE;
    p->info=x;
    p->pNext=NULL;
    return p;
}
struct Stack{
    NODE *top;
};
bool empty(const Stack &s){
    return (s.top==NULL);
}
void CreateEmptyStack(Stack &s){
    s.top=NULL;
}
void push(Stack &s, float x){
    NODE *p=CreateNode(x);
    if(s.top==NULL) s.top= p;
    else {
        p->pNext=s.top;
        s.top=p;
    }
}
void pop (Stack &s) {
    if(s.top==NULL) return;
    NODE *p= s.top;
    s.top=s.top->pNext;
    delete p;
}
float& top(Stack s) {
    return s.top->info;
}
bool isOperator(char x){
    return ( (x=='-') || (x=='+')|| (x=='*') || (x=='/') || (x=='^') );
}
bool isBracket(char x){
    return ( (x=='(') || (x==')') );
}
void InputPostFix(char postix[], int &n){
    char k;
    cin >> k;
    n=0;
    while (k!='#'){
        postix[n++] = k;
        cin >> k;
    }
}
float evaluate_expression(char postfix[], int n){
    Stack s;
    CreateEmptyStack(s);

    for (int i=0; i<n; i++){
        char token=postfix[i];
        if (token>='0' && token<='9'){
            push(s, token-'0');
        }
        else if (isOperator(token)){
            float right=top(s);
            pop(s);
            float left=top(s);
            pop(s);

            float result;
            switch (token){
                case '+': result=left+right; break;
                case '-': result=left-right; break;
                case '*': result=left*right; break;
                case '/': result=left/right; break;
                case '^': result=pow(left, right); break;
            }
            push(s, result);
        }
    }

    return top(s);
}

int main() {
    char postfix[MAXN];
    int np;

    InputPostFix(postfix, np);
    // Output(postfix, np);

    cout.precision(3);
    cout << evaluate_expression(postfix, np);

    return 0;
}
