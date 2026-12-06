#include <iostream>
#include <locale>
#include <string>
using namespace std;
int main(){
    int n;
    setlocale(LC_ALL,".65001");
    cout << "Введите кол-во строк: ";
    cin >> n;
    string* a=new string[n];
    cin.ignore();
    cout << "Введите сами строки через ентер:" << endl;
    for(int i=0;i<n;i++){
        getline(cin,a[i]);
    }
    cout << "Изначальный массив: ";
    for(int i=0;i<n;i++){
        cout << a[i] << " ";
    }
    cout << endl;
    cout << "Массив без буквы a: ";
    if(a[0][0]!='a')
        cout << a[0][0] << " ";
    for(int i=1;i<n;i++){
        if(a[i][0]!='a')
            cout << a[i] << " ";
    }
    cout << endl;
    delete[]a;
    return 0;
}
