#ifndef TRIPLE_H
#define TRIPLE_H
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

class custom_allocator{
private:
    struct wrapper{
        int a, b, c;
        wrapper(int _a, int _b, int _c): a(_a), b(_b), c(_c){}
        friend bool operator==(const wrapper& fir, const wrapper& sec);
        friend bool operator!=(const wrapper& fir, const wrapper& sec);
        friend bool operator<(const wrapper& fir, const wrapper& sec);
        friend ostream& operator<<(ostream& os, const wrapper & item);
        int operator[](const int index){
            int mod_index = index % 3;
            if(mod_index==0) return a;
            else if(mod_index==1) return b;
            else return c;
        }
        wrapper operator+(const wrapper& other){
            return wrapper(a+other.a, b+other.b, c+other.c);
        }
        wrapper operator*(const wrapper& other){
            return wrapper(a*other.a, b*other.b, c*other.c);
        }
    };
    friend bool operator==(const wrapper& fir, const wrapper& sec){
        return fir.a==sec.a && fir.b==sec.b && fir.c==sec.c;
    }
    friend bool operator!=(const wrapper& fir, const wrapper& sec){
        return !(fir==sec);
    }
    friend bool operator<(const wrapper& fir, const wrapper& sec){
        return (fir.a+fir.b)<(sec.a+sec.b);
    }
    struct wrapper_cmp_only_a{
        bool operator()(const wrapper& fir, const wrapper& sec) const {
            return fir.a < sec.a;
        }
    };
    friend ostream& operator<<(ostream& os, const wrapper& item){
        return os << "(" << item.a << "," << item.b << "," << item.c << ")";
    }
    
    int n;
public:
    custom_allocator(int _n): n(_n){}
    ~custom_allocator(){};
    void peek(){
        // randomly allocate n number for vec_a, vec_b, vec_b in range [0, 100)
        vector<int> vec_a(n), vec_b(n), vec_c(n);
        for(int i=0;i<n;i++){
            vec_a[i] = rand()%10;
            vec_b[i] = rand()%10;
            vec_c[i] = rand()%10;
        }
        vector<wrapper> peek_sort;
        for(int i=0;i<n;i++)
            peek_sort.emplace_back(vec_a[i], vec_b[i], vec_c[i]);
        sort(peek_sort.begin(), peek_sort.end());
        priority_queue<wrapper, vector<wrapper>, wrapper_cmp_only_a> pq(peek_sort.begin(), peek_sort.end());
        // peek the original content first
        cout << "original" << endl;
        for(int i=0;i<n;i++){
            cout << vec_a[i] << " " << vec_b[i] << " " << vec_c[i] << endl;
        }
        // peek the sort version
        cout << "sort" << endl;
        for(int i=0;i<n;i++){
            cout << peek_sort[i] << endl;
        }
        // peek the pq
        cout << "pq" << endl;
        while(!pq.empty()){
            cout << pq.top() << endl;
            pq.pop();
        }

        auto tmp = peek_sort[0] + peek_sort[1];
        cout <<"test op+" << endl;
        cout << peek_sort[0] <<" " << peek_sort[1] << endl;
        cout << "hah" << endl;
        cout << tmp << endl;
        auto tmp2 = peek_sort[0] * peek_sort[1];
        cout <<"test op*" << endl;
        cout << peek_sort[0] <<" " << peek_sort[1] << endl;
        cout << "hah" << endl;
        cout << tmp2 << endl;
        cout << "test eq" << endl;
        cout << (peek_sort[0]==peek_sort[1]) << endl;
        cout << "test neq" << endl;
        cout << (peek_sort[0]!=peek_sort[1]) << endl;
        cout << peek_sort[0][0] << " " << peek_sort[0][1] << " " << peek_sort[0][2] << endl;
    }
};

#endif