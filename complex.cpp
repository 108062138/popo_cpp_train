#include <iostream>
#include <math.h>
#include <vector>
#include <algorithm>
#include "complex.h"
using namespace std;

complex_number operator +(const complex_number& lhs, const complex_number& rhs){complex_number temp(lhs); temp+=rhs; return temp;}
complex_number operator -(const complex_number& lhs, const complex_number& rhs){complex_number temp(lhs); temp-=rhs; return temp;}
complex_number operator *(const complex_number& lhs, const complex_number& rhs){complex_number temp(lhs); temp*=rhs; return temp;}

complex_number& complex_number::operator +=(const complex_number& other){
    *this->real += *other.real;
    *this->imag += *other.imag;
    return *this;
}
complex_number& complex_number::operator -=(const complex_number& other){
    *this->real -= *other.real;
    *this->imag -= *other.imag;
    return *this;
}
complex_number& complex_number::operator *=(const complex_number& other){
    double tmp_real = *this->real*(*other.real) - *this->imag* (*other.imag);
    double tmp_imag = *this->real*(*other.imag) + *this->imag* (*other.real);
    *this->real = tmp_real;
    *this->imag = tmp_imag;
    return *this;
}
complex_number& complex_number::operator =(const complex_number& other){
    if(this==&other) return *this;
    complex_number tmp(other);
    this->swap(tmp);
    return *this;
}

double complex_number::length()const{
    double i = *this->real, j = *this->imag;
    return sqrt(i*i+j*j);
}

bool complex_number::verify(){
    complex_number a(1,3), b(5, -7);
    complex_number c = a + b;
    complex_number d =  a*b;
    complex_number ans_a_mul_b(26,8); // (1+3i)*(5-7i) = 26+8i

    // Test arithmetic
    if(c != complex_number(6,-4)) return false;
    if((ans_a_mul_b!=d)) return false;
    complex_number three(3,0);
    if(a+a+a!=a*three) return false;

    // Test Copy Constructor (e = a) and Deep Copy
    complex_number e = a;
    if (e != a) return false; // Check for value equality
    e += complex_number(10, 10); // Modify e
    if (e == a) return false; // Check that a is unchanged (deep copy success)
    
    // Test Assignment Operator (f = a)
    complex_number f(100, 100);
    f = a;
    if (f != a) return false;
    f -= complex_number(1, 1);
    if (f == a) return false;

    // test size
    complex_number g(2, 3), h(4, 5), i(-1, -1), j(0, 0), k(1, 1), l(2, 2);
    vector<complex_number> v = {g, h, i, j, k, l};
    sort(v.begin(), v.end());
    for(auto complex: v){
        cout << complex << " ";
    }
    cout << endl;

    return true;
}