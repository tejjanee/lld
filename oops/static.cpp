// Static member:
// - Belongs to the class rather than an individual object.
// - Only one shared copy exists.
// - Can be accessed using ClassName::member.
#include <iostream>
#include <string>
using namespace std;

class Employee {

public:

    string name;
    int salary;

    static int cnt;

    Employee(string n, int s) {
        name = n;
        salary = s;
    }

    void display() {
      cnt++;
        cout << name << " " << salary << endl;
    }
};

// Definition outside the class
int Employee::cnt = 0;

int main() {

    Employee e1("Rahul", 50000);
    Employee e2("Amit", 60000);

    e1.display();
    e2.display();
      e1.display();
    e2.display();
      e1.display();
    e2.display();
      e1.display();
    e2.display();

   cout<<Employee::cnt<<endl;

    

    return 0;
}
