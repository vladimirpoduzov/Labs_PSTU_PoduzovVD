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
            Pushback(queue,str);
        }
        return queue;
    }
    bool QueueIsEmpty(Queue* queue){
        return queue->size==0;
    }
    void Pushback(Queue* queue,string str){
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
        Node* temp=queue->head;
        queue->head=temp->next;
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
                Pushback(queue,queue->head->key);
                Pop(queue);
                i++;
            }
            else{
                Pop(queue);
            }
        }
    }
    void AddElem(Queue* queue,int count, int number){
        int i =1;
        while(i<number){
            Pushback(queue,queue->head->key);
            Pop(queue);
            i++;
        }
        string key;
        for(int j=1;j<=count;j++){
            cin >> key;
            Pushback(queue,key);
        }
        for(i;i<=queue->size-count;i++){
            Pushback(queue,queue->head->key);
            Pop(queue);
        }
    }
    void show(){
        Node* temp = head;
        while(temp != nullptr){
            cout << temp->key << " ";
            temp = temp->next;
        }
    }
};
int main(){
    int n;
    setlocale(LC_ALL,".65001");
    cin >> n;
    Queue s;
    for(int i = 0; i < n; ++i){
        string temp;
        cin >> temp;
        s.Pushback(&s,temp);
    }
    s.show();
    string f;
    cout << endl;
    cin >> f;
    s.Pushback(&s,f);
    s.show();
    cout << endl;
    s.Pop(&s);
    s.show();
    cout << endl;
    int x,y;
    cin >> x >> y;
    s.AddElem(&s,x,y);
    s.show();
    cout << endl;
    string z;
    cin >> z;
    s.RemoveElem(&s,z);
    s.show();
    return 0;
}
