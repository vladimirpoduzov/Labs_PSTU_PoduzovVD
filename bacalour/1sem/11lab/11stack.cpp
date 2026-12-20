#include <iostream>
#include <locale>
using namespace std;
struct Node{
    int data;
    Node* next_ptr;
};
struct Stack{
    int size = 0;
    Node* head = nullptr;
    void SetNode(Node*& temp,int data,Node* next_ptr){
        temp=new Node;
        temp -> next_ptr =next_ptr;
        temp -> data = data;
    }
    void pushFront(Stack& MyStack,const int& data){
        Node* new_node;
        SetNode(new_node,data,MyStack.head);
        MyStack.head = new_node;
        MyStack.size++;
    }
    void PushBack(Stack& MyStack,const int& data){
        Node* new_node;
        SetNode(new_node,data,nullptr);
        if(MyStack.head==nullptr){
            MyStack.head = new_node;
        }
        else{
            Node* temp = MyStack.head;
            while(temp->next_ptr!=nullptr){
                temp = temp->next_ptr;
            }
            temp->next_ptr = new_node;
        }
        MyStack.size++;
    }
    void Pop(Stack& MyStack){
        if(MyStack.head!=nullptr){
            Node* delete_elem=MyStack.head;
            MyStack.head = MyStack.head->next_ptr;
            delete delete_elem;
            MyStack.size--;
        }
    }
    void Insert(Stack& MyStack,int k,const int& data){
        if(k<0||k>MyStack.size){
            return;
        }
        if(k==0){
            pushFront(MyStack,data);
            return;
        }
        Node* prev = getAt(MyStack,k-1);
        if(prev==nullptr){
            return;
        }
        Node* new_node;
        SetNode(new_node,data,prev->next_ptr);
        prev->next_ptr = new_node;
        MyStack.size++;
    }
    Node* getAt(Stack& MyStack, int k){
        if(k<0||k>=MyStack.size){
            return nullptr;
        }
        Node* temp = MyStack.head;
        int i = 0;
        while(temp!=nullptr&&i!=k){
            temp = temp->next_ptr;
            i++;
        }
        if(i!=k){
            return nullptr;
        }
        return temp;
    }
    void Erase(Stack& MyStack,int k,int r){
        for(int i=0;i<r;i++){
            if(k<0||k>=MyStack.size){
                break;
            }
            if(k==0){
                Pop(MyStack);
            }
            else{
                Node* prev = getAt(MyStack,k-1);
                if(prev==nullptr||prev->next_ptr==nullptr){
                    break;
                }
                Node* delete_elem = prev->next_ptr;
                prev->next_ptr = delete_elem->next_ptr;
                delete delete_elem;
                MyStack.size--;
            }
        }
    }
    void delet(Stack& MyStack){
        while(MyStack.head!=nullptr){
            Node* delete_elem=MyStack.head;
            MyStack.head = MyStack.head->next_ptr;
            delete delete_elem;
            MyStack.size--;
        }
    }
    void Show(Stack& MyStack){
        Node * temp = MyStack.head;
        while(temp!= nullptr){
            cout << temp->data << " ";
            temp = temp->next_ptr;
        }
        cout << endl;
        return;
    }
    void Sort(Stack& MyStack){
        if(MyStack.head==nullptr||MyStack.head->next_ptr==nullptr){
            return;
        }
        Node* sorted = nullptr;
        Node* temp = MyStack.head;
        while(temp!=nullptr){
            Node* next = temp->next_ptr;
            if(sorted==nullptr||sorted->data>=temp->data){
                temp->next_ptr = sorted;
                sorted = temp;
            }
            else{
                Node* current = sorted;
                while(current->next_ptr!=nullptr&&current->next_ptr->data<temp->data){
                    current = current->next_ptr;
                }
                temp->next_ptr = current->next_ptr;
                current->next_ptr = temp;
            }
            temp = next;
        }
        MyStack.head = sorted;
    }
};
int main(){
    setlocale(LC_ALL,".65001");
    Stack s;
    int n,j,r;
    cin >> n;
    for(int i=0;i<n;i++){
        cin >> j;
        s.pushFront(s,j);
    }
    s.Show(s);
    cout << "добавить элемент n в начало: ";
    cin >> j;
    s.pushFront(s,j);
    s.Show(s);
    cout << "добавить элемент n в конец: ";
    cin >> j;
    s.PushBack(s,j);
    s.Show(s);
    cout << "добавить по индексу k элемент n: ";
    int k;
    cin >> k >> j;
    s.Insert(s,k,j);
    s.Show(s);
    cout << "добавить слева от индекса k элемент n: ";
    cin >> k >> j;
    s.Insert(s,k-1,j);
    s.Show(s);
    cout << "добавить справа от индекса k элемент n: ";
    cin >> k >> j;
    s.Insert(s,k+1,j);
    s.Show(s);
    cout << "убрать, начиная с индекса k, r элементов: ";
    cin >> k >> r;
    s.Erase(s,k,r);
    s.Show(s);
    cout << "добавить, начиная с индекса k, r элементов: ";
    cin >> k >> r;
    for(int i=0;i<r;i++){
        cin >> j;
        s.Insert(s,k,j);
        k++;
        s.Show(s);
    }
    cout << "отсортированный стек: ";
    s.Sort(s);
    s.Show(s);
    cout << "удалили стек: ";
    s.delet(s);
    s.Show(s);
    return 0;
}
