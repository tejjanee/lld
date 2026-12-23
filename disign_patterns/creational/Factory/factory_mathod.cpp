
#include <iostream>
using namespace std;

// 1. Common interface for all notifications
class Notification {
public:
    virtual void send() = 0;

    virtual ~Notification() {}
};

// 2. Concrete notification classes

class EmailNotification : public Notification {
public:
    void send() override {
        cout << "Sending Email Notification" << endl;
    }
};

class SMSNotification : public Notification {
public:
    void send() override {
        cout << "Sending SMS Notification" << endl;
    }
};

class PushNotification : public Notification {
public:
    void send() override {
        cout << "Sending Push Notification" << endl;
    }
};

// 3. Parent Factory class
class NotificationFactory {
public:
    virtual Notification* createNotification() = 0;

    virtual ~NotificationFactory() {}
};

// 4. Concrete Factory classes

class EmailFactory : public NotificationFactory {
public:
    Notification* createNotification() override {
        return new EmailNotification();
    }
};

class SMSFactory : public NotificationFactory {
public:
    Notification* createNotification() override {
        return new SMSNotification();
    }
};

class PushFactory : public NotificationFactory {
public:
    Notification* createNotification() override {
        return new PushNotification();
    }
};

// 5. Service class
class NotificationService {
public:
    void sendNotification(NotificationFactory* factory) {

        // Factory creates the required notification
        Notification* notification = factory->createNotification();

        // Service sends the notification
        notification->send();

        // Free allocated memory
        delete notification;
    }
};

// 6. Main function
int main() {

    NotificationService service;

    EmailFactory emailFactory;
    SMSFactory smsFactory;
    PushFactory pushFactory;

    service.sendNotification(&emailFactory);
    service.sendNotification(&smsFactory);
    service.sendNotification(&pushFactory);

    return 0;
}
