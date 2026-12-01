#include <stdio.h>
#include <iostream>
#include <cstring>
using namespace std;
struct kniga{
    char name[100];
    char author[100];
    int god;
    int pages;
};
int main(){
    setlocale(LC_ALL,".65001");
    FILE* f;
    int n,k=0;
    f = fopen("main.txt","wb");
    if(f == NULL)
        return 1;
    cout << "Количество книг: ";
    cin >> n;
    cin.ignore();
    for(int i = 0; i < n; ++i){
        kniga a;
        cout << "Название: ";
        cin.getline(a.name, 100);
        cout << "Автор: ";
        cin.getline(a.author, 100);
        cout << "Год издания: ";
        cin >> a.god;
        cout << "кол-во страниц: ";
        cin >> a.pages;
        cin.ignore();
        fwrite(&a,sizeof(kniga),1,f);
        cout << endl;
    }
    fclose(f);
    kniga y[100];
    f = fopen("main.txt","rb");
    if(f == NULL)
        return 1;
    while(fread(&y[k],sizeof(kniga),1,f)==1)
        k++;
    fclose(f);
    if(k > 3){
        for(int i =0;i<k-3; ++i)
            y[i] =y[i+3];
        k -=3;
    }
    else
        k =0;
    kniga b;
    cout << "Название новой книженции: ";
    cin.getline(b.name,100);
    cout << "Автор: ";
    cin.getline(b.author,100);
    cout << "Год издания: ";
    cin >> b.god;
    cout << "Кол-во страниц: ";
    cin >> b.pages;
    cin.ignore();
    char o[100];
    cout << "Перед какой книгой вставить (название): ";
    cin.getline(o, 100);
    int l= -1;
    for(int i = 0; i < k; ++i){
        if(strcmp(y[i].name, o)==0){
            l = i;
            break;
        }
    }
    if(l ==-1)
        l = k;
    for(int i = k; i > l; --i)
        y[i] = y[i-1];
    y[l] = b;
    k++;
    f = fopen("main.txt","wb");
    if(f == NULL)
        return 1;
    for(int i = 0; i < k; ++i)
        fwrite(&y[i],sizeof(kniga),1,f);
    fclose(f);
    f = fopen("main.txt","rb");
    if(f == NULL)
        return 1;
    kniga a;
    while(fread(&a,sizeof(kniga),1,f)==1)
        cout << "Название книги: " << a.name << endl << "Имя автора: " << a.author << endl << "Год выхода: " << a.god << endl << "Страниц: " << a.pages << endl;
        cout << endl;
    fclose(f);
    return 0;
}
