#include <iostream>
#include <locale>
using namespace std;
struct Node{
    int data;
    Node* prev;
    Node* next;
    Node(int value){
        next = nullptr;
        prev = nullptr;
        data = value;
    }
};
struct List{
    Node* head;
    Node* tail;
    int size;
    List(){
        head = nullptr;
        tail = nullptr;
        size = 0;
    }
    void List::pushFront(int value){
        Node* newNode = new Node(value);
        newNode->next = head;
        if(head!=nullptr){
            head->prev=newNode;
        }
        else{
            tail=newNode;
        }
        head = newNode;
        size++;
    }
    void List::pushBack(int value){
        Node* newNode = new Node(value);
        newNode->prev = tail;
        if(tail!=nullptr){
            tail->next=newNode;
        }
        else{
            head=newNode;
        }
        tail = newNode;
        size++;
    }
    void List::popFront(){
        if(head==nullptr){
            return;
        }
        Node* temp = head;
        head=head->next;
        if(head!=nullptr){
            head->prev=nullptr;
        }
        else{
            tail=nullptr;
        }
        delete temp;
        size--;
    }
    void List::popBack(){
        if(head==nullptr){
            return;
        }
        Node* temp = tail;
        tail=tail->prev;
        if(tail!=nullptr){
            tail->next=nullptr;
        }
        else{
            head=nullptr;
        }
        delete temp;
        size--;
    }
    Node* List::getAt(int k){
        if(k<0||k>=size){
            return nullptr;
        }
        Node* temp;
        int i;
        if(k<=size/2){
            temp=head;
            i=0;
            while(i<k){
                temp=temp->next;
                i++;
            }
        }
        else{
            temp=tail;
            i=size-1;
            while(i>k){
                temp=temp->prev;
                i--;
            }
        }
        return temp;
    }
    void List::insert(int k,int value){
        Node* current=getAt(k-1);
        if(current==nullptr){
            return;
        }
        Node* newNode = new Node(value);
        newNode->next=current->next;
        newNode->prev = current;
        if(current->next!=nullptr){
            current->next->prev=newNode;
        }
        else{
            tail=newNode;
        }
        current->next=newNode;
        size++;
    }
    void List::erase(int k){
        Node* current = getAt(k);
        if(current==nullptr){
            return;
        }
        if(current->prev!=nullptr){
            current->prev->next=current->next;
        }
        else{
            head=current->next;
        }
        if(current->next!=nullptr){
            current->next->prev=current->prev;
        }
        else{
            tail=current->prev;
        }
        delete current;
        size--;
    }
    void List::Show(){
        Node* temp = head;
        while(temp != nullptr){
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
    void List::delet(){
        Node* temp = head;
        while(temp != nullptr){
            Node* next = temp->next;
            delete temp;
            temp = next;
        }
        head = nullptr;
        tail = nullptr;
        size = 0;
    }
    void List::sort(){
        if(head == nullptr || head->next == nullptr){
            return;
        }
        Node* sorted = nullptr;
        Node* current = head;
        while(current != nullptr){
            Node* next = current->next;
            if(sorted == nullptr || sorted->data >= current->data){
                current->next = sorted;
                if(sorted != nullptr){
                    sorted->prev = current;
                }
                current->prev = nullptr;
                sorted = current;
            }
            else{
                Node* temp = sorted;
                while(temp->next != nullptr && temp->next->data < current->data){
                    temp = temp->next;
                }
                current->next = temp->next;
                if(temp->next != nullptr){
                    temp->next->prev = current;
                }
                current->prev = temp;
                temp->next = current;
            }
            current = next;
        }
        head = sorted;
        tail = head;
        while(tail->next != nullptr){
            tail = tail->next;
        }
    }
};
int main(){
    setlocale(LC_ALL,".65001");
    int n, k, r, p; 
    cin >> n;
    List list;
    cout << "Вводим: ";
    for(int i = 0; i < n; ++i){
        int a; 
        cin >> a;
        list.pushBack(a);
    }
    list.Show();
    cout << "добавим элемент в начало: "; 
    cin >> n;
    list.pushFront(n);
    list.Show();
    cout << "добавим элемент в конец: "; 
    cin >> n;
    list.pushBack(n);
    list.Show();
    cout << "добавим по индексу k элемент n: "; 
    cin >> k >> n;
    list.insert(k, n);
    list.Show();
    cout << "добавим перед элементом с индексом k элемент n: "; 
    cin >> k >> n;
    list.insert(k, n);
    list.Show();
    cout << "добавим после элемента с индексом k элемент n: "; 
    cin >> k >> n;
    list.insert(k+1, n);
    list.Show();
    cout << "удалим r элементов, начиная с p: "; 
    cin >> r >> p;
    for(int i = 0; i < r; i++){
        list.erase(p);
        list.Show();
    }
    cout << "добавим r элементов, начиная с p: "; 
    cin >> r >> p;
    for(int i = 0; i < r; i++){
        cin >> n;
        list.insert(p,n);
        p++;
        list.Show();
    }
    cout << "отсортированный список ";
    list.sort();
    list.Show();
    list.delet();
    cout << "удалённый список ";
    list.Show();
    return 0;
}
