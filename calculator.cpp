#include <iostream>
using namespace std;
int main(){
    double num1, num2;
    double result;
    char Operation;
    double memory = 0;   // Memory similation (RAM)
    int Choice;

cout<<"Mini Calculator with Memory Simulation \n ";
do{
    cout<<"\nChoose an Option:\n";
    cout<<"1. New calculatıion\n";
    cout<<"2. Show memory\n";
    cout<<"3. Clear memory \n";
    cout<<"Choice:";
    cin>>Choice;

    if(Choice==1){
        cout<<"Enter first number :";
        cin>> num1;

        cout<<"Enter operation (+ - * /)";
        cin>> Operation;

        cout<<"Enter second number:";
        cin>> num2;

        if (Operation=='+')
        memory=num1+num2;
        else if(Operation=='-')
        memory=num1-num2;
        else if(Operation=='*')
        memory=num1*num2;
        else if(Operation=='/'){
            if (num2==0){
                cout<<"Error: Division by zero!\n";
                continue;
            }else
            memory= num1/num2;   
        }else{
            cout<<"Invalid Operation!\n";
            continue;
        }
         cout<<"Result stored in memory:"<<memory<<endl;


    }
    else if(Choice==2){
        cout<<"Current memory value:"<<memory<<endl;
    }
    else if(Choice==3){
        memory= 0;
        cout<<"Memory cleared.\n";
    }
    else if(Choice==4){
        cout<<"Program exited.\n";
    }
    else{
        cout<<"Invalid Choice!\n";
    }


} while (Choice!=4);


















    return 0;
}