#include <iostream>
#include <locale>
using namespace std;
struct Node{
    int data;
    Node* next;
    Node* prev;
    Node(int a){
        data = a; 
        next = nullptr; 
        prev = nullptr;
    }
};
struct List{
    Node* head; 
    Node* tail;
    int size = 0;
    List(){
        head = nullptr; 
        tail = nullptr;
    }
    void pushfront(int a){
        Node* newNode = new Node(a);
        if(head == nullptr){
            head = newNode; 
            tail = newNode;
        }
        else{
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }
    void pushback(int a){
        Node* newNode = new Node(a);
        if(tail == nullptr){
            head = newNode; 
            tail = newNode;
        }
        else{
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }
    void popback(){
        if(tail == nullptr) 
            return;
        Node* newNode = tail;
        tail = tail->prev;
        if(tail == nullptr) 
            head = nullptr;
        else 
            tail->next = nullptr;
        delete newNode;
        size--;
    }
    void popfront(){
        if(head == nullptr) 
            return;
        Node* newNode = head;
        head = head->next;
        if(head == nullptr) 
            tail = nullptr;
        else 
            head->prev = nullptr;
        delete newNode;
        size--;
    }
    Node* getAt(int n){
        if(n < 0 || n >= size) 
            return nullptr;
        Node* newNode = head;
        for(int i = 0; i < n; ++i) 
            newNode = newNode->next;
        return newNode;
    }
    void incert(int n, int a){
        if(n < 0 || n > size){
            cout << "Incorrect index" << endl; return; 
        }
        if(n == 0){ 
            pushfront(a); return; 
        }
        Node* b = getAt(n-1);
        Node* newNode = new Node(a);
        newNode->prev = b;
        newNode->next = b->next;
        if(b->next == nullptr) 
            tail = newNode;
        else 
            b->next->prev = newNode;
        b->next = newNode;
        size++;
    }
    void postincert(int n, int a){
        if(n < 0 || n >= size){ 
            cout << "Incorrect index" << endl; 
            return; 
        }
        Node* b = getAt(n);
        Node* newNode = new Node(a);
        newNode->prev = b;
        newNode->next = b->next;
        if(b->next == nullptr) 
            tail = newNode;
        else 
            b->next->prev = newNode;
        b->next = newNode;
        size++;
    }
    void previncert(int n, int a){
        if(n < 0 || n >= size){ 
            cout << "Incorrect index" << endl; 
            return; 
        }
        if(n == 0){ 
            pushfront(a); 
            return; 
        }
        Node* b = getAt(n);
        Node* newNode = new Node(a);
        newNode->prev = b->prev;
        newNode->next = b;
        b->prev->next = newNode;
        b->prev = newNode;
        size++;
    }
    void incounter(){
        for(Node* i = head; i != nullptr; i = i->next){
            cout << i->data << " ";
        }
        cout << endl;
    }
    void newelements(int n, int k){
        for(int i = 0; i < n; ++i){
            int a; cin >> a;
            incert(k, a); ++k;
        }
    }
    void sort(){
        if(head == nullptr || head->next == nullptr) 
            return;
        int* m = new int[size];
        int j = 0, s = size;
        for(Node* i = head; i != nullptr; i = i->next, ++j) 
            m[j] = i->data;
        for(int i = 0; i < s; ++i){
            int min = m[i], n = i;
            for(int j = i; j < s; ++j){
                if(m[j] <= min){
                    min = m[j]; n = j;
                }
            }
            m[n] = m[i];
            m[i] = min;
        }
        for(int i = 0; i < s; ++i){
            pushback(m[i]); 
            popfront(); 
            cout << m[i] << " ";
        }
        delete[] m;
    }
    void del(){
        while(head != nullptr) 
            popfront();
    }
    void delet(int count, int k){
        Node* start = getAt(k);
        if(start == nullptr){
            cout << "Incorrect index" << endl;
            return;
        }
        for(int i = 0; i < count && start != nullptr; ++i){
            Node* todel = start;
            start = start->next;
            if(todel->prev == nullptr) 
                head = start;
            else 
                todel->prev->next = start;
            if(start == nullptr) 
                tail = todel->prev;
            else 
                start->prev = todel->prev;
            delete todel;
            size--;
        }
    }
};
int main(){
    setlocale(LC_ALL,".65001");
    int n, k, count; 
    cin >> n;
    List list;
    cout << "Вводим: ";
    for(int i = 0; i < n; ++i){
        int a; 
        cin >> a;
        list.pushback(a);
    }
    list.incounter();
    cout << " добавим элемент в начало: "; 
    cin >> n;
    list.pushfront(n);
    list.incounter();
    cout << "добавим элемент в конец: "; 
    cin >> n;
    list.pushback(n);
    list.incounter();
    cout << "добавим элемент перед элементом с индексом: "; 
    cin >> k >> n;
    list.previncert(k, n);
    list.incounter();
    cout << "добавим элемент после элемента с индексом: "; 
    cin >> k >> n;
    list.postincert(k, n);
    list.incounter();
    cout << "удалим n элементов: "; 
    cin >> count >> k;
    list.delet(count, k);
    list.incounter();
    cout << "добавим n элементов: "; 
    cin >> count >> k;
    list.newelements(count, k);
    list.incounter();
    cout << "отсортированный список" << endl;
    list.incounter();
    list.sort();
    list.del();
    return 0;
}
