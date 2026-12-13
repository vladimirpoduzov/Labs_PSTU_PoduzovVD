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
    void Push(Stack& MyStack,const int& data){
        Node* new_node;
        SetNode(new_node,data,MyStack.head);
        MyStack.head = new_node;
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
    void ClearStack(Stack& MyStack){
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
        return;
    }
};
int main(){
    Stack s;
    int n;
    cin >> n;
    for(int i=0;i<n;i++){
        int temp;
        cin >> temp;
        s.Push(s,temp);
    }
    s.Show(s);
    int j;
    cout << endl;
    cin >> j;
    s.Push(s,j);
    s.Show(s);
    cout << endl;
    s.Pop(s);
    s.Show(s);
    s.ClearStack(s);
    return 0;
}
