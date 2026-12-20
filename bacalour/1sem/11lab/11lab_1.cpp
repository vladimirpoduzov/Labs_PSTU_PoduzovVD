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
    List(){
        head = nullptr;
    }
    void List::pushFront(int value){
        Node* newNode = new Node(value);
        newNode -> next = head;
        head = newNode;
    }
    void List::pushBack(int value){
        Node* newNode = new Node(value);
        if(head==nullptr){
            head=newNode;
            return;
        }
        Node* current = head;
        while(current->next!=nullptr){
            current = current->next;
        }
        current->next = newNode;
    }
    void List::popFront(){
        if(head=nullptr){
            return;
        }
        Node* temp = head;
        head=head->next;
        delete temp;
        return;
    }
    Node * List::getAt(int k){
        if(k<0){
            return nullptr;
        }
        int i = 0;
        Node* temp = head;
        while(temp!=nullptr&&i!=k){
            temp=temp->next;
            i++;
        }
        if(k!=i){
            return nullptr;
        }
        return temp;
    }
    void List::insert(int k,int data){
        Node * left = getAt(k-1);
        if(left == nullptr){
            return;
        }
        Node * temp = new Node(data);
        temp-> next = left->next;
        left->next=temp;
    }
    void List::erase(int k){
        Node * left = getAt(k-1);
        Node * right = getAt(k+1);
        Node * temp = getAt(k);
        if(temp==nullptr){
            return;
        }
        if(left!=nullptr && right!=nullptr){
            left->next=right;
        }
        else{
            if(left==nullptr && right!=nullptr){
                head=right;
            }
            else{
                if(left!=nullptr && right==nullptr){
                    left->next=nullptr;
                }
                else{
                    head==nullptr;
                }
            }
        }
        delete temp;
        return;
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
    }
    void List::sort(){
        if(head == nullptr||head->next == nullptr){
            return;
        }
        Node* sorted = nullptr;
        Node* current = head;
        while(current != nullptr){
            Node* next = current->next;
            if(sorted == nullptr || sorted->data >= current->data){
                current->next = sorted;
                sorted = current;
            }
            else{
                Node* temp = sorted;
                while(temp->next != nullptr && temp->next->data < current->data){
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
            current = next;
        }
        head = sorted;
    }
};
int main(){
    setlocale(LC_ALL,".65001");
    int a, n, k, r; 
    cin >> a;
    List list;
    cout << "Вводим: ";
    for(int i = 0; i < a; ++i){
        int a;
        cin >> a;
        list.pushBack(a);
    }
    list.Show();
    cout << "Добавить n перед списком: ";
    cin >> n;
    list.pushFront(n);
    list.Show();
    cout << "Добавить n после списка: ";
    cin >> n;
    list.pushBack(n);
    list.Show();
    cout << "Добавить по индексу k элемент n: ";
    cin >> k >> n;
    list.insert(k,n);
    list.Show();
    cout << "Добавить перед индекса k элемент n: ";
    cin >> k >> n;
    list.insert(k-1,n);
    list.Show();
    cout << "Добавить после индексом k элемент n ";
    cin >> k >> n;
    list.insert(k+1,n);
    list.Show();
    cout << "Добавить r элементов, начиная с k: ";
    cin >> r >> k;
    for(int i =0;i<r;i++){
        cin >> n;
        list.insert(k,n);
        list.Show();
        k++;
    }
    cout << "Удалить r элементов, начиная с k: ";
    cin >> r >> k;
    for(int i =0;i<r;i++){
        list.erase(k);
        list.Show();
    }
    list.sort();
    cout << "После сортировки: ";
    list.Show();
    list.delet();
    cout << "После удаления: ";
    list.Show();
    return 0;
}
