
#include <bits/stdc++.h>
using namespace std;

// ======================================
// FUNCTION OVERLOADING
// ======================================

class Calculator {
public:

    // Same function name, different parameters
    int add(int a, int b) {
        return a + b;
    }

    // Different number of parameters
    int add(int a, int b, int c) {
        return a + b + c;
    }

    // Different parameter types
    double add(double a, double b) {
        return a + b;
    }
};


// ======================================
// FUNCTION OVERRIDING
// ======================================

class Animal {
public:

    // Virtual function allows runtime polymorphism
    virtual void sound() {
        cout << "Animal makes a sound" << endl;
    }
};

class Dog : public Animal {
public:

    // Overriding the parent's sound() function
    void sound() override {
        cout << "Dog barks" << endl;
    }
};


int main() {

    // Function Overloading
    Calculator c;

    cout << "Function Overloading:" << endl;

    cout << c.add(10, 20) << endl;
    cout << c.add(10, 20, 30) << endl;
    cout << c.add(10.5, 20.5) << endl;


    // Function Overriding
    cout << "\nFunction Overriding:" << endl;

    Animal* a = new Dog();

    // Calls Dog's sound() because of virtual function
    a->sound();

    delete a;

    return 0;
}
