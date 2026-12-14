
#include <bits/stdc++.h>
using namespace std;

class Employee {
public:
    string name;
    int* salary;  // Pointer: stores the address of an integer

    // Parameterized Constructor
    Employee(string n, int s) {
        name = n;

        // Dynamic memory allocation
        // new allocates memory on the heap and returns its address
        salary = new int(s);
    }

    // Copy Constructor (Deep Copy)
// & because exact object we want to pass
// const means do not change the param object 
    Employee(const Employee& other) {
        name = other.name;

        // Create NEW memory and copy the actual value
        // Do not simply copy the pointer address!
        salary = new int(*other.salary);
    }

    // Destructor: releases dynamically allocated memory
    ~Employee() {
        delete salary;
    }
};

int main() {

    // Create first employee
    Employee e1("Rahul", 50000);

    // Copy constructor is automatically called
    Employee e2 = e1;

    // Change the original employee's data
    e1.name = "Rohit";
    *e1.salary = 60000;

    cout << "Employee 1: " << e1.name << endl;
    cout << "Salary 1: " << *e1.salary << endl;

    cout << "Employee 2: " << e2.name << endl;
    cout << "Salary 2: " << *e2.salary << endl;

    return 0;
}
