#include <iostream>
#include <locale>
#include <string>
using namespace std;
struct Node{
    char data;
    Node* next;
};
struct Stack{
    Node* head = nullptr;
    int size = 0;
    void pop(){
        if(head==nullptr)
            return;
        Node* newNode = head;
        head = head->next;
        delete newNode;
        size--;
    }
    void push(char t){
        Node* newNode = new Node;
        newNode->data = t;
        newNode->next = head;
        head = newNode;
        size++;
    }
};
int main(){
    setlocale(LC_ALL,".65001");
    string s;
    getline(cin, s);
    Stack skobka;
    for(int i = 0; i < s.size(); ++i){
        if((s[i] != '[' && s[i] != ']' && s[i] != '{' && s[i] != '}' && s[i] != '(' && s[i] != ')')||(s[i] == ' '))
            s.erase(i);
    }
    for(int i = 0; i < s.size(); ++i){
        if(s[i] == '(')
            skobka.push('(');
        if(s[i] == '[')
            skobka.push('[');
        if(s[i] == '{')
            skobka.push('{');
        if((s[i] == ')' && i != 0 && s[i-1] == '(')||(s[i] == ']' && i != 0 && s[i-1] == '[')||(s[i] == '}' && i != 0 && s[i-1] == '{'))
            skobka.pop();
    }
    if(skobka.size)
        cout << "Последовательность некорекна";
    else
        cout << "Последовательность коррекна";
    return 0;
}
