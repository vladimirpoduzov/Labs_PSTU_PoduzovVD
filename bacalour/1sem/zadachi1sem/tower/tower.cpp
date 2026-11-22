#include <iostream>
#include <locale>
using namespace std;
void t(int n,int s, int y, int k){
    if(n<=0)
        return;
    t(n-1,s,k,y);
    cout << s << " => " << y << endl;
    t(n-1,k,y,s);
}
int main(){
    int n =5;
    setlocale(LC_ALL,".65001");
    cout << "Порядок действий Ханойской башни" << endl;
    t(n,1,3,2);
    return 0;
}
