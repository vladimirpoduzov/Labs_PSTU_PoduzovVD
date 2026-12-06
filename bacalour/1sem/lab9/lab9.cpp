#include <iostream>
#include <locale>
#include <stdio.h>
#include <string>
using namespace std;
int main(){
    setlocale(LC_ALL,".65001");
    FILE* f1,* f2;
    int k =0;
    f1 = fopen("r1.txt","r");
    f2 = fopen("r2.txt","w");
    if(f1== NULL||f2 == NULL)
        return 1;
    char l[500];
    char w[100][50];
    int lens[100];
    while(fgets(l, sizeof(l), f1) != NULL){
        int v = 0;
        int len = 0;
        for(int i = 0; ; i++){
            char c = l[i];
            if((c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\0')){
                if(len > 0){
                    lens[v]=len;
                    v++;
                    len=0;
                }
                if(c == '\0')
                    break;
            }
            else{
                w[v][len] = c;
                len++;
            }
        }
        bool d = false;
        for(int i =0; i < v; i++)
            for(int j =i+1; j < v; j++){
                int z = 1;
                if(lens[i] != lens[j])
                    z = 0;
                else
                    for(int t = 0; t < lens[i]; t++)
                        if(w[i][t] != w[j][t])
                            z = 0;
                if(z==true)
                    d = true;
            }
        if(d==false){
            for(int i = 0; i < v; i++){
                for(int t = 0; t < lens[i]; t++)
                    fputc(w[i][t], f2);
                fputc(' ', f2);
            }
            fputc('\n', f2);
        }
    }
    fclose(f1);
    fclose(f2);
    f2 = fopen("r2.txt", "r");
    if (f2 == NULL)
        return 1;
    if (fgets(l, sizeof(l), f2) != NULL)
        for (int i = 0; l[i] != '\0'; i++)
            if (l[i] == 'a'||l[i] == 'e'||l[i] == 'i'||l[i] == 'o'||l[i] == 'u'||l[i] == 'y')
                k++;
    fclose(f2);
    cout << "Количество гласных букв в строке: " << k << endl;
    return 0;
}
