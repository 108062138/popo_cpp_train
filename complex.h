#ifndef COMPLEX_H
#define COMPLEX_H
#include <iostream>
using namespace std;
class complex_number{
    private:
        double* real; double* imag;
    public:
        complex_number(double r=0, double i=0){
            real = new double(r);
            imag = new double(i);
        }
        complex_number(const complex_number& other){
            real = new double(*other.real);
            imag = new double(*other.imag);
        }
        friend ostream& operator << (ostream& os,const complex_number& item){
            return os << "(" <<*item.real << "," << *item.imag << ")";
        }
        
        complex_number& operator +=(const complex_number& other);
        complex_number& operator -=(const complex_number& other);
        complex_number& operator *=(const complex_number& other);
        complex_number& operator =(const complex_number& other);
        double length() const;
        friend bool operator==(const complex_number& lhs,const complex_number& rhs){
            return (*lhs.real==*rhs.real && *lhs.imag==*rhs.imag);
        }
        friend bool operator!=(const complex_number& lhs, const complex_number& rhs){
            return !(lhs==rhs);
        }
        friend bool operator<(const complex_number& lhs, const complex_number& rhs){
            double a = lhs.length(), b = rhs.length();
            return a<b;
        }
        bool verify();
        ~complex_number(){
            delete real;
            delete imag;
        }
        void swap(complex_number& other) noexcept {
            using std::swap;
            std::swap(real, other.real);
            std::swap(imag, other.imag);
        }
};

complex_number operator +(const complex_number& lhs, const complex_number& rhs);
complex_number operator -(const complex_number& lhs, const complex_number& rhs);
complex_number operator *(const complex_number& lhs, const complex_number& rhs);


#endif