#include <iostream>
using namespace std;

/*------İleriye dönük bildirim------------*/
double add (double a, double b);
double subtract(double a,double b);
double multiply(double a,double b);
double divide(double a,double b);

int add(int a,int b);
int subtract(int a,int b);

double calculate(double a,double b, double(*Operation)(double,double));//callback
/*--------Inline function--------*/
inline void  printResult (double result){
    cout<<"Result:"<<result<<endl;

}
/*------Operation selection (char)-------*/
double (*selectOperation(char op))(double,double){
    if(op=='+') return &add;
    if(op=='-') return &subtract;
    if(op=='*') return &multiply;
    if(op=='/') return &divide;
    return nullptr;
}
/*--------Function (double)----------*/
double add(double a, double b){return a + b;}
double substract(double a, double b){return a -b;}
double multiply(double a, double b){ return a *b;}
double divide(double a, double b){
    if(b== 0){
        cout<<"Error: Division by zero!\n";
        return 0; }
        return a / b;
}
/*------Overloading---------*/
int add (int a,int b){ return a + b;}
int subtract(int a,int b){ return a - b;}

/*-------Callback calculation---------*/
double calculate(double a, double b,double(*Operation)(double,double)){
    return Operation(a,b);
}
int main(){
    double num1,num2;
    int Choice;
    char Op;
    //RAM simulation: memory variable
    double memory= 0;

    int choice;
    cout<< "Mini Calculator +Memory Simulation\n";
    do{
        cout<<"\n===MENU===\n";
        cout<<"1) New calculation\n";
        cout<<"2) Show memory\n";
        cout<<"3)Clear memory\n";
        cout<<"4) Use memory value in calculation\n";
        cout<<"Exit\n";
        cout<<"Choice:";
        cin>>choice;

        if (choice ==1){
            cout<<"Enter first number:";
            cin>>num1;
            cout<<"Choose Operation(+ - * /):";
            cin>>Op;
        cout<<"Enter second number:";
        cin>> num2;
        // select operation using function pointer (callback)
        double(*fn)(double,double)=selectOperation(Op);
        if (fn==nullptr){
            cout<<"Invalid Operation!\n";
            continue;
        }
        //calculate using callback
        double result=calculate(num1,num2,fn);
        //print result uusing inline function
        printResult(result);
        //ask user whether to store result in memory
        char save;
        cout<<"Store result in memory?  (y/n):";
        cin>>save;
        if(save=='y' || save =='Y' ){
            memory = result;
            cout<<"Result stored in memory(RAM simulation).\n";
        }

        }else if(Choice==2){
            cout<<"Memory:"<<memory<<endl;
        }else if(Choice==3){
            memory= 0;
            cout<<"Memory cleared.\n";
        }else if (Choice==4){
            cout<<"Memory value:"<<memory<<endl;
            cout<<"Choose Operation(+ - * /):";
            cin>>Op;

            cout<<"Enter another number:";
            cin>>num2;
            double(*fn)(double,double)=selectOperation(Op);
            if(fn==nullptr){
                cout<<"Invalid Operation!\n";
                continue;
            }
            double result =calculate(memory,num2,fn);
            printResult(result);
            char update;
            cout<<"Update memory with this result? (y/n):";
            cin>>update;
            if(update=='y' || update =='Y' ){
                memory=result;
                cout<<"Memory updated.\n";
            }
        }else if (Choice==5){
            cout<<"Exiting program...\n";
        }else{
            cout<<"Invalid Choice!\n";
        }

    }while (Choice!=5);
    //small tech demo(overloading+ default parameter)
    cout<<"\n---Mini Technical Demo----\n";
    cout<<"Overloading (int): add(2,3)="<<add(2,3)<<endl;
    cout<<"Default parameter: divide(10)="<<divide(10,1)<<"(10/1)\n";

    return 0;
}