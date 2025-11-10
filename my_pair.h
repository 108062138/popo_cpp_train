#ifndef MY_PAIR_H
#define MY_PAIR_H
#include <string>
#include <iostream>

using namespace std;

template <typename T1, typename T2>
class my_pair{
    public:
    T1 a;
    T2 b;
    my_pair(T1 a, T2 b): a(a), b(b){}
    my_pair(const my_pair &other) : a(other.a), b(other.b) {}
    friend ostream& operator << (ostream& os, const my_pair<T1, T2> &p){
        return os << "[" << p.a <<", "<<p.b<<"]";
    }
    my_pair& operator = (const my_pair& other){
        if(this==&other) return *this;
        my_pair tmp(other.a, other.b);
        this->a = tmp.a;
        this->b = tmp.b;

        return *this;
    }
    friend bool operator < (const my_pair& lhs, const my_pair& rhs){
        if(lhs.a < rhs.a){
            return true;
        } else if(lhs.a==rhs.a){
            if(lhs.b<rhs.b) return true;
            else return false;
        }else return false;
    }
    friend bool operator == (const my_pair& lhs, const my_pair& rhs){
        return ((lhs.a == rhs.a) && (lhs.b==rhs.b));
    }
    bool verify(){
        my_pair<int, string> x(123, "4");
        my_pair<int, string> y(100, "5");
        cout << "x:" << x << " and y: " << y << endl;
        if(a==b)cout << "a:" << a<<" "<<b<<" is equal" << endl;
        else cout << "a:" << a<<" "<<b<<" isn't equal" << endl;
        return true;
    }
};

#endif