#include <iostream>
#include <locale>
#include <cmath>
using namespace std;
double ac(double x){
    return (acos(x)-sqrt(1-0.3*(pow(x,3))));
}
double fac(double x){
    return -1/sqrt(1.0-x*x)+ 0.45*x*x/sqrt(1-0.3*pow(x,3));
}
double p(double x){
    return cos(sqrt(1.0-0.3*pow(x,3)));
}
int main(){
    setlocale(LC_ALL,".65001");
    double e=0.000001;
    double x,a=0,b=1;
    x = (a+b)/2;
    while(abs(a-b)>e){
        if((ac(a)*ac(x))>0){
            a=x;
        }
        else{
            b=x;
        }
        x = (a+b)/2;
        cout << "Метод половинного деления " << x << endl;
    }
    cout << endl;
    double x1,a1=0,b1=1;
    x1 = (a1+b1)/2;
    while(abs(ac(x1))>e){
        x1 = x1 - (ac(x1)/fac(x1));
        cout << "Метод Ньютона " << x1 << endl;
    }
    cout << endl;
    double y=0,x2,a2=0,b2=1;
    x2 = (a2+b2)/2;
    while(abs(x2-y)>e){
        y= x2;
        x2 = p(x2);
        cout << "Метод итераций " << x2 << endl;
    }
    return 0;
}
