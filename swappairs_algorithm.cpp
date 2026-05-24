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

class llist {
private:
    node* head;
public:
    llist() {
        head = NULL;
    }
    node* swappair(node* head) {   // ✅ corrected return type
        if (head == NULL || head->next == NULL) {
            return head;
        }
        node* prev = NULL;
        node* first = head;
        node* sec = first->next;
        while (first != NULL && sec != NULL) {
            node* third = sec->next;
            sec->next = first;
            first->next = third;
            if (prev != NULL) {
                prev->next = sec;
            } else {
                head = sec;   // ✅ corrected: update head
            }
            prev = first;
            first = third;
            if (third != NULL) {
                sec = third->next;
            } else {
                sec = NULL;
            }
        }
        return head;
    }
};
