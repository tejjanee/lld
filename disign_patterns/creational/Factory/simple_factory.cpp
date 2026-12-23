
#include <iostream>
using namespace std;

class EmailNotification {
public:
    void send() {
        cout << "Sending Email" << endl;
    }
};

class SMSNotification {
public:
    void send() {
        cout << "Sending SMS" << endl;
    }
};

class NotificationFactory {
public:
    static void createNotification(string type) {

        if (type == "EMAIL") {
            EmailNotification email;
            email.send();
        }
        else if (type == "SMS") {
            SMSNotification sms;
            sms.send();
        }
    }
};

int main() {
    NotificationFactory::createNotification("EMAIL");
    NotificationFactory::createNotification("SMS");
}
