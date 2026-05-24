#include <iostream>
#include <list>
using namespace std;

class node {
public:
    int val;
    node* prev;
    node* next;
    node* child;   // ✅ added
    node(int v) {
        val = v;
        prev = NULL;
        next = NULL;
        child = NULL;   // ✅ initialize
    }
};

class Llist {
    node* head;
public:
    Llist() {
        head = NULL;
    }
    node* flatten(node* head) {
        if (head == NULL) {
            return head;
        }
        node* temp = head;
        while (temp != NULL) {
            if (temp->child != NULL) {
                node* next = temp->next;
                temp->next = flatten(temp->child);
                temp->next->prev = temp;
                temp->child = NULL;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                if (next != NULL) {
                    temp->next = next;
                    next->prev = temp;
                    temp = temp->next;
                }
            }
            temp = temp->next;   // ✅ move forward
        }
        return head;
    }
};
