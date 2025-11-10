#include <iostream>
#include <vector>
#include <array>
#include "complex.h"
#include "my_pair.h"
#include "transport.h"
#include "triple.h"
#include "queue.h"
using namespace std;

typedef int (*ISR_handler)(int, int);

int handle_add(int a, int b){return a+b;}
int handle_sub(int a, int b){return a-b;}
int handle_div(int a, int b){return a/b;}

struct wrapper{
    wrapper(int* p): ptr(p) {}
    int *ptr;
    void operator=(int value){
        *ptr = value + value;
    }
};

struct wrap_iter{
    int* a;
    wrapper operator[](int i){
        return wrapper{a+i};
    }
};

void test_cast(){
    int n = 5;// num of vechicle

    vector<vehicle*> park;
    // up-cast 
    for(int i=0;i<n;i++){
        // randomly pick a type among trunk, train
        int type = rand()%2;
        if(type==0){
            int w = rand()% 10;
            int l = rand()% 10;
            int load = rand()% 10;
            park.push_back(new trunk(w,l,load));
        }else{
            int w = rand()% 10;
            int l = rand()% 10;
            int load = rand()% 10;
            park.push_back(new train(w,l,load));
        }
    }

    // down-cast
    for(auto&v:park){
        // pick the train
        train* train_ptr = dynamic_cast<train*>(v);
        trunk* trunk_ptr = dynamic_cast<trunk*>(v);
        if(train_ptr){
            train_ptr->honk();
            train_ptr->honk(3);
            train_ptr->dudu();
        }
        if(trunk_ptr){
            trunk_ptr->honk();
            trunk_ptr->bang();
        }
    }
}

void test_special_index(){
    array<int, 5> vec{0, 1, 2, 3, 4};
    wrap_iter it{vec.data()};
    it[2] = 100;
    it[4] = 20;
    for(auto val:vec){
        cout << val << " ";
    }
}

void test_complex(){
    complex_number a(1,2), b(2,1);
    my_pair<complex_number, complex_number> mp(a,b);
    bool res = a.verify();
    cout << res << endl;
    mp.verify();
}

void test_function_pointer(){
    ISR_handler hd[] = {
        handle_add, handle_sub, handle_div
    };
    for(int i=0;i<5;i++){
        // randomly pick value
        int a = rand()%10;
        int b = rand()%10;
        int type = rand()%3;
        cout << "(" << a << "," << b  << ") => type:" << type << " and see: " << hd[type](a,b) << endl;
    }
}

void test_custom_allocator(){
    custom_allocator ca(10);
    ca.peek();
}

void test_queue(){
    my_queue<int> q(10);
    for(int i=0;i<10;i++)
        q.en_queue(i);
    while(!q.empty())
        cout << q.de_queue() << endl;
    my_queue<string> q_str(5);
    for(int i=0;i<10;i++)
        q_str.en_queue(string(3, 'a' + i));
    while(!q_str.empty())
        cout << q_str.de_queue() << endl;
}

void bubble_sort(vector<int>& vec){
    int n = vec.size();
    for(int i=0;i<n;i++){
        for(int j=0;j<n-i-1;j++){
            if(vec[j] > vec[j+1]) swap(vec[j], vec[j+1]);
        }
    }
}

void insertion_sort(vector<int>& vec){
    int n = vec.size();
    int swap_index = n-1;
    while(swap_index!=0){
        int max_val = INT_MIN;
        int max_index = -1;
        for(int i=0;i<=swap_index;i++){
            if(max_val < vec[i]){
                max_val = vec[i];
                max_index = i;
            }
        }
        swap(vec[max_index], vec[swap_index]);
        swap_index--;
    }
}

void merge(vector<int>&vec, int lb, int mid, int rb){
    int n = rb-lb+1;
    vector<int> left(mid-lb+1, 0);
    vector<int> right(rb - (mid+1)+1, 0);
    for(int i=lb;i<=mid;i++)
        left[i-lb] = vec[i];
    for(int i=mid+1;i<=rb;i++)
        right[i-(mid+1)] = vec[i];
    // merge two sorted list
    int il = 0, ir = 0, cur = lb;
    while(il<left.size() && ir < right.size()){
        if(left[il] >= right[ir]){
            vec[cur] = right[ir];
            cur++; ir++;
        }else{
            vec[cur] = left[il];
            cur++; il++;
        }
    }
    while(1){
        if(il==left.size() && ir==right.size()) break;
        if(il!=left.size()){
            vec[cur] = left[il];
            cur++; il++;
        }else{
            vec[cur] = right[ir];
            cur++; ir++;
        }
    }
}

void mergesort(vector<int>& vec, int lb, int rb){
    if(lb>=rb) return;
    int mid = lb + (rb-lb)/2;
    mergesort(vec, lb, mid);
    mergesort(vec, mid+1, rb);
    merge(vec, lb, mid, rb);
}

void test_sort(int n){
    // randomly generate n numbers
    vector<int> vec(n);
    for(int i=0;i<n;i++)
        vec[i] = rand()%n;
    for(auto val:vec) cout << val << " ";
    cout << endl;
    // bubble sort
    vector<int> vec_for_bubble = vec;
    bubble_sort(vec_for_bubble);
    // insertion sort
    vector<int> vec_for_insertion = vec;
    insertion_sort(vec_for_insertion);
    // mergesort
    vector<int> vec_for_merge = vec;
    mergesort(vec_for_merge, 0, n-1);
    // demo
    cout << "bubble" << endl;
    for(auto val:vec_for_bubble) cout << val << " ";
    cout << endl;
    cout << "insert" << endl;
    for(auto val:vec_for_insertion) cout << val << " ";
    cout << endl;
    cout << "merge" << endl;
    for(auto val:vec_for_merge) cout << val << " ";
    cout << endl;
}

int main(){
    // test_cast();
    // test_special_index();
    // test_complex();
    // test_function_pointer();
    // test_custom_allocator();
    // test_queue();
    test_sort(10);
    return 0;
}