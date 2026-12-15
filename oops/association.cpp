// - Which objects communicate with each other?
// - Which object owns another object?
// - Can an object exist independently?
// - What happens when one object is destroyed?
// - Is an object used temporarily or kept for a long time?
// teacher-student,movie-actor
#include <iostream>
#include <vector>
using namespace std;

class Camera {
public:
    int cameraId;

    Camera(int id) : cameraId(id) {}
};

class Unit {
public:
    int unitId;

    // References to existing cameras
    vector<Camera*> cameras;

    Unit(int id) : unitId(id) {}

    void addCamera(Camera* camera) {
        cameras.push_back(camera);
    }

    void showCameras() {
        for (Camera* camera : cameras) {
            cout << camera->cameraId << endl;
        }
    }
};

int main() {

    Camera c1(101);
    Camera c2(102);

    Unit u1(1);

    u1.addCamera(&c1);
    u1.addCamera(&c2);

    u1.showCameras();

}


// or
// class Car {
// public:
//     void start() {
//         cout << "Car started" << endl;
//     }
// };

// class Driver {
// public:
//     void drive(Car& car) {
//         car.start();
//     }
// };
