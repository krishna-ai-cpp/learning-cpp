#include <iostream>
#include <unordered_map>
using namespace std;

class node{
    public:
    int key;
    int val;
    node* next;
    node* prev;
    node(int k, int v){
        key = k;
        val = v;
        prev = next = NULL;
    }
};
class LRU{
    node* head;
    node* tail;
    int lim;
    unordered_map<int,node*>m;
    void addNode(node* newnode) {
        node* oldnext = head->next;
        head->next = newnode;
        newnode->prev = head;
        newnode->next = oldnext;
        oldnext->prev = newnode;
    }
    void delnode(node* oldnode){
        node* oldprev = oldnode->prev;
        node* oldnext = oldnode->next;
        oldprev->next = oldnext;
        oldnext->prev = oldprev;
    }
    public:
    LRU(int capacity){
        lim = capacity;
        head = new node(-1,-1);
        tail = new node(-1,-1);
        head->next = tail;
        tail->prev = head; 
    }
    int get(int key){
        if(m.find(key) == m.end()){
            return -1;
        }
        node* ans = m[key];
        delnode(ans);
        addNode(ans);
        return ans->val;
    }
    void put(int key, int val){
        if(m.find(key) != m.end()){
            node* oldnode = m[key];
            delnode(oldnode);
            m.erase(key);
            delete oldnode;
        }
        if(m.size() == lim){
            node* last = tail->prev;
            m.erase(last->key);
            delnode(last);
            delete last;
        }
        node* newnode = new node(key, val);
        addNode(newnode);
        m[key] = newnode;
    }
};
int main() {
    LRU cache(2);  // capacity = 2

    cache.put(1, 10);
    cache.put(2, 20);

    cout << "Get(1): " << cache.get(1) << endl;  // should return 10

    cache.put(3, 30);  // evicts key 2

    cout << "Get(2): " << cache.get(2) << endl;  // should return -1 (not found)
    cout << "Get(3): " << cache.get(3) << endl;  // should return 30

    cache.put(4, 40);  // evicts key 1

    cout << "Get(1): " << cache.get(1) << endl;  // should return -1 (not found)
    cout << "Get(3): " << cache.get(3) << endl;  // should return 30
    cout << "Get(4): " << cache.get(4) << endl;  // should return 40

    return 0;
}
