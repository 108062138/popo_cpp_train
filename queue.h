#ifndef MY_QUEUE_H
#define MY_QUEUE_H
#include <string>
#include <climits>
#include <iostream>
using namespace std;

template<typename T>
class my_queue{
    struct node{
        T val;
        node* next;
        node* prev;
        node(T _val): val(_val){}
        node(){}
    };
    int q_max;
    int sz;
    node* head, *tail;
    
    public:
    my_queue(int _q_max):q_max(_q_max), sz(0){
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
    }
    bool en_queue(T val){
        if(q_max == sz) return false;
        node* tmp = new node(val);
        tmp->next = head->next;
        tmp->prev = head;
        head->next->prev = tmp;
        head->next = tmp;
        sz++;
        return true;
    }
    T de_queue(){
        if(sz==0) return head->val;
        node* tmp = tail->prev;
        T res = tmp->val;
        tmp->prev->next = tail;
        tail->prev = tmp->prev;
        sz--;
        delete tmp;
        return res;
    }
    bool empty(){
        return sz==0;
    }
};

#endif