#include <iostream> 
using namespace std;

class vehicle {
    int weight;
    public:
    int length;
    vehicle(int w, int l): weight(w), length(l){}
    virtual void honk(){
        cout << "in vehice" << weight<<" " << length << endl;
    }
};

class trunk: public vehicle{
    int load;
    public:
    trunk(int w, int l, int load): vehicle(w,l), load(load){}
    void honk() override {
        cout << "in trunk" << " " << length << " with load: " << load << endl;
    }
    void bang(){
        cout << "bang bang" <<endl;
    }
};

class train: public vehicle{
    int num_of_passenger;
    public:
    train(int w, int l, int n): vehicle(w,l), num_of_passenger(n){}
    void honk() override {
        cout << "in train" << " " << length << " with passenger: " << num_of_passenger << endl;
    }
    void honk(int a){cout << "hehe" << endl;}
    void dudu(){
        cout << "du du" << endl;
    }
};