#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    string make;
    string model;
    int year;

public:
    Vehicle(string m, string ml, int y)
        : make(m), model(ml), year(y) {}

    virtual ~Vehicle() {}

    virtual void displayInfo() const {
        cout << "Make: " << make << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
    }

    virtual double calculateRentalCost(int days) const = 0;
};
class Car : public Vehicle {
    int numDoors;

public:
    Car(string m, string ml, int y, int doors)
        : Vehicle(m, ml, y), numDoors(doors) {}

    double calculateRentalCost(int days) const override {
        double baseRate = 50.0; 
        return baseRate * days;
    }

    void displayInfo() const override {
        cout << "\n[Car Details]\n";
        Vehicle::displayInfo();
        cout << "Number of Doors: " << numDoors << endl;
    }
};
class SUV : public Vehicle {
    bool fourWheelDrive;

public:
    SUV(string m, string ml, int y, bool fourWD)
        : Vehicle(m, ml, y), fourWheelDrive(fourWD) {}

    double calculateRentalCost(int days) const override {
        double baseRate = 80.0; 
        if (fourWheelDrive)
            baseRate += 20; 
        return baseRate * days;
    }

    void displayInfo() const override {
        cout << "\n[SUV Details]\n";
        Vehicle::displayInfo();
        cout << "Four-Wheel Drive: " << (fourWheelDrive ? "Yes" : "No") << endl;
    }
};


class Truck : public Vehicle {
    double cargoCapacity; // in tons

public:
    Truck(string m, string ml, int y, double capacity)
        : Vehicle(m, ml, y), cargoCapacity(capacity) {}

    double calculateRentalCost(int days) const override {
        double baseRate = 100.0; 
        double extra = cargoCapacity * 10; 
        return (baseRate + extra) * days;
    }

    void displayInfo() const override {
        cout << "\n[Truck Details]\n";
        Vehicle::displayInfo();
        cout << "Cargo Capacity: " << cargoCapacity << " tons" << endl;
    }
};
int main() {
    Vehicle* vehicles[3];

    vehicles[0] = new Car("Toyota", "Corolla", 2022, 4);
    vehicles[1] = new SUV("Jeep", "Wrangler", 2023, true);
    vehicles[2] = new Truck("Volvo", "FH16", 2021, 15);

    cout << "=== Vehicle Rental System ===\n";

    for (int i = 0; i < 3; ++i) {
        vehicles[i]->displayInfo();
        cout << "Rental Cost for 5 days: $"
             << vehicles[i]->calculateRentalCost(5) << endl;
        cout << "----------------------------" << endl;
    }

    for (int i = 0; i < 3; ++i)
        delete vehicles[i];

    return 0;
}


