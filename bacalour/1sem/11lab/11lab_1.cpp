#include <iostream>
#include <locale>
using namespace std;
struct Node{
    int data;
    Node* next;
    Node(int a){
        data = a;
        next = nullptr;
    }
};
struct List{
    Node* head;
    Node* tail;
    int size =0;
    List(){
        head = nullptr;
        tail = nullptr;
    }
    void pushFront(int a){
        Node* newNode=new Node(a);
        if(head == nullptr){
            head = newNode;
            tail = head;
            newNode->next = nullptr;
            return;
        }
        newNode->next = head;
        head = newNode;
        size++;
    }
    void pushBack(int a){
        Node* newNode = new Node(a);
        if(head == nullptr){
            head = newNode;
            tail = head;
            return;
        }
        tail->next = newNode;
        tail = newNode;
        size++;
    }
    void popback(){
        if(head == nullptr)
            return;
        if(head->next == nullptr){
            delete head;
            head = nullptr;
            size = 0;
        }
        else{
            Node* newNode = head;
            while(newNode->next != tail)
                newNode = newNode->next;
            delete newNode->next;
            tail = newNode;
            tail->next = nullptr;
            size--;
        }
    }
    void popfront(){
        if(head == nullptr)
            return;
        if(head->next == nullptr){
            delete head;
            head = nullptr;
            size = 0;
        }
        else{
            Node* newNode = head;
            head = newNode->next;
            delete newNode;
            size--;
        }
    }
    Node* getAt(int a){
        --a;
        if(a < 0 || a >= size)
            return nullptr;
        Node* newNode = head;
        int i = 0;
        while(i < a){
            newNode = newNode->next;
            ++i;
        }
        if(i == a)
            return newNode;
        else
            return nullptr;
    }
    void previncert(int a, int a){
        Node* newNode = new Node(a);
        Node* b = getAt(a);
        if(b == nullptr){
            cout << "Incorrect index" << endl;
            return;
        }
        if(b->next == nullptr){
            pushBack(newNode->data); 
            return;
        }
        newNode->next = b->next;
        b->next = newNode;
    }
    void incert(int a, int a){
        Node* newNode = new Node(a);
        Node* b = getAt(a);
        if(b == nullptr){
            cout << "Incorrect index" << endl;
            return;
        }
        if(b->next == nullptr){
            pushBack(newNode->data);
            return;
        }
        newNode->next = b->next;
        b->next = newNode;
    }
    void postincert(int a, int a){
        Node* newNode = new Node(a);
        Node* b = getAt(a+1);
        if(b == nullptr){
            cout << "Incorrect index" << endl;
            return;
        }
        if(b->next == nullptr){
            pushBack(newNode->data); 
            return;
        }
        newNode->next = b->next;
        b->next = newNode;
    }
    void incounter(){
        for(Node* i = head; i != nullptr; i = i->next){
            cout << i->data << " ";
        }
        cout << endl;
    }
    void newelements(int a, int n){
        for(int i = 0; i < a; ++i){
            int a;
            cin >> a;
            incert(n, a);
            ++n;
        }
        size += a;
    }
    void sort(){
        if(head == nullptr||head->next == nullptr)
            return;
        int* m = new int[size+1];
        int j = 0,s = size+1;
        for(Node* i = head; i != nullptr; i = i->next, ++j)
            m[j] = i->data;
        for(int i = 0; i < s; ++i){
            int min = m[i], a;
            for(int j = i; j < s; ++j){
                if(m[j] <= min){
                    min = m[j]; 
                    a = j;
                }
            }
            m[a] = m[i];
            m[i] = min;
        }
        for(int i = 0; i < s; ++i){
            pushBack(m[i]); 
            popfront(); 
            cout << m[i] << " ";
        }
        delete[] m;
    }
    void del(){
        while(head != nullptr)
            popback();
        head = nullptr;
        size = 0;
    }
    void delet(int count, int n){
        Node* start = getAt(n-1); 
        Node* end = start;
        if(start == nullptr){
            for(int i = 0; i < count; ++i)
                popfront();
            return;
        }
        for(int i = 0; i <= count && end != nullptr; ++i) 
            end = end->next;
        if(end == nullptr) 
            for(int i = 0; i < count; ++i) 
                popback();
        Node* newNode = start->next;
        for(int i = 0; i < count; ++i){
            Node* todel = newNode;
            newNode = newNode->next;
            delete todel;
        }
        start->next = end;
    }
};
int main(){
    setlocale(LC_ALL,".65001");
    int a, n, count; 
    cin >> a;
    List list;
    cout << "Вводим: ";
    for(int i = 0; i < a; ++i){
        int a; cin >> a;
        list.pushBack(a);
    }
    list.incounter();
    cout << "добавим элемент в начало: ";
    cin >> a;
    list.pushFront(a);
    list.incounter();
    cout << "Добавим элемент в конец: ";
    cin >> a;
    list.pushBack(a);
    list.incounter();
    cout << "Добавим элемент перед элемента с индексом: ";
    cin >> n >> a;
    list.previncert(n, a);
    list.incounter();
    cout << "Добавим элемент после элемента с индексом: ";
    cin >> n >> a;
    list.postincert(n, a);
    list.incounter();
    cout << "Удалим a элементов: ";
    cin >> count >> n;
    list.delet(count, n);
    list.incounter();
    cout << "добавим a элементов: ";
    cin >> count >> n;
    list.newelements(count, n);
    list.incounter();
    cout << "Отсортировали список" << endl;
    list.sort();
    list.del();
    return 0;
}
