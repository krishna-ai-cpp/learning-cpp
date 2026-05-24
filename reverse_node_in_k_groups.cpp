#include <iostream>
#include <list>
using namespace std;

class node {
public:
    int val;
    node* next;
    node(int v){
        val = v;
        next = NULL;
    }
};
class Llist {
    node* head;
public:
    Llist() {
        head = NULL;
    }
    node* reverse(node* head, int k){
        if(head == NULL){
            cout << "NOTHING TO REVERSE";
        }
        node* temp = head;
        int cnt = 0;
        while(cnt < k){
            if(temp == NULL){
                return head;
            }
            temp = temp->next;
            cnt++;
        }
        node* prev = reverse(temp, k);
        temp = head;
        cnt = 0;
        while(cnt < k){
            node* next = temp->next;
            temp->next = prev;
            prev = temp; 
            temp = next;
            cnt++;
        }
        return prev;
    }
};
