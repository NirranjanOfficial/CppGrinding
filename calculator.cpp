#include<iostream>

using namespace std;

int main()
{
    cout<<"Enter your operation"<<endl;
    char op;
    cin>>op;
    cout<<"The operation to be done is: "<<op<<endl;
    int a = 1, b = 9, c;

    switch (op)
    {
    case '+':
        c = a+b;
        cout<<"The result is "<<c<<endl;
        break;
    
    case '-':
        c = a-b;
        cout<<"The result is "<<c<<endl;
        break;
    
    case '/':
        c = a/b;
        cout<<"The result is "<<c<<endl;
        break;    

    
    default:
        cout<<"Worng operation";
        break;
    } 

    
    return 0;
}