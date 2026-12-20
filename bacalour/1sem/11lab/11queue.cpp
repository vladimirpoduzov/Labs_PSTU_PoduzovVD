#include <iostream>
#include <locale>
#include <string>
using namespace std;
struct Node{
    string key;
    Node* next=nullptr;
};
struct Queue{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size =0;
    Queue * CreateQueue(int size){
        Queue* queue = new Queue;
        string str;
        for(int i =1;i<=size;i++){
            cin >> str;
            PushBack(queue,str);
        }
        return queue;
    }
    bool QueueIsEmpty(Queue* queue){
        return queue->size==0;
    }
    void PushFront(Queue* queue, string str){
        Node* newNode = new Node;
        newNode->key = str;
        newNode->next = queue->head;
        queue->head = newNode;
        if(queue->tail==nullptr){
            queue->tail = newNode;
        }
        queue->size++;
    }
    void PushBack(Queue* queue,string str){
        if(!QueueIsEmpty(queue)){
            Node* newNode = new Node;
            queue->size++;
            newNode->key = str;
            newNode->next = nullptr;
            queue->tail->next=newNode;
            queue->tail=newNode;
        }
        else{
            Node* newNode = new Node;
            queue->size=1;
            newNode->key=str;
            queue->head=newNode;
            queue->tail=newNode;
        }
    }
    void Pop(Queue* queue){
        if(QueueIsEmpty(queue)){
            return;
        }
        Node* temp=queue->head;
        queue->head=temp->next;
        if(queue->head==nullptr){
            queue->tail=nullptr;
        }
        delete temp;
        queue->size--;
    }
    void RemoveElem(Queue* queue,string k){
        if(QueueIsEmpty(queue)){
            return;
        }
        int i = 1;
        while(i<=queue->size){
            if(queue->head->key!=k){
                PushBack(queue,queue->head->key);
                Pop(queue);
                i++;
            }
            else{
                Pop(queue);
            }
        }
    }
    void AddElem(Queue* queue,int r, int number){
        int i =1;
        while(i<number){
            PushBack(queue,queue->head->key);
            Pop(queue);
            i++;
        }
        string key;
        for(int j=1;j<=r;j++){
            cin >> key;
            PushBack(queue,key);
        }
        for(i;i<=queue->size-r;i++){
            PushBack(queue,queue->head->key);
            Pop(queue);
        }
        show();
    }
    void sort(Queue* queue){
        if(queue->head==nullptr||queue->head->next==nullptr){
            return;
        }
        Node* sorted = nullptr;
        Node* temp = queue->head;
        while(temp!=nullptr){
            Node* next = temp->next;
            if(sorted==nullptr||sorted->key>=temp->key){
                temp->next = sorted;
                sorted = temp;
            }
            else{
                Node* current = sorted;
                while(current->next!=nullptr&&current->next->key<temp->key){
                    current = current->next;
                }
                temp->next = current->next;
                current->next = temp;
            }
            temp = next;
        }
        queue->head = sorted;
        queue->tail = sorted;
        while(queue->tail->next!=nullptr){
            queue->tail = queue->tail->next;
        }
    }
    void Erase(Queue* queue,int k,int r){
        if(queue->size==0||k<0||k>=queue->size||r<=0){
            return;
        }
        if(r>queue->size-k){
            r=queue->size-k;
        }
        int i = 1;
        while(i<=k){
            PushBack(queue,queue->head->key);
            Pop(queue);
            i++;
        }
        for(int j=0;j<r;j++){
            Pop(queue);
        }
        int remaining = queue->size-k;
        for(i=0;i<remaining;i++){
            PushBack(queue,queue->head->key);
            Pop(queue);
        }
        show();
    }
    void delet(Queue* queue){
        while(queue->head!=nullptr){
            Pop(queue);
        }
    }
    void show(){
        Node* temp = head;
        while(temp != nullptr){
            cout << temp->key << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};
int main(){
    int n,k,r;
    string j;
    setlocale(LC_ALL,".65001");
    cin >> n;
    Queue s;
    for(int i = 0; i < n; ++i){
        string temp;
        cin >> temp;
        s.PushBack(&s,temp);
    }
    cout << "добавить элемент n в начало: " << endl;
    cin >> j;
    s.PushFront(&s,j);
    s.show();
    cout << "добавить элемент n в конец: " << endl;
    cin >> j;
    s.PushBack(&s,j);
    s.show();
    cout << "добавить по индексу k элемент n: " << endl;
    cin >> k;
    s.AddElem(&s,1,k+1);
    cout << "добавить перед элементом с индексом k элемент n: " << endl;
    cin >> k;
    s.AddElem(&s,1,k+1);
    cout << "добавить после элемента с индексом k элемент n: " << endl;
    cin >> k;
    s.AddElem(&s,1,k+2);
    cout << "добавить r элементов, начиная с индекса k: " << endl;
    cin >> r >> k;
    s.AddElem(&s,r,k+1);
    cout << "убрать r элементов, начиная с индекса k: " << endl;
    cin >> r >> k;
    s.Erase(&s,k,r);
    cout << "сортированная очередь: " << endl;
    s.sort(&s);
    s.show();
    cout << "удалённая очередь " << endl;
    s.delet(&s);
    s.show();
    return 0;
}
