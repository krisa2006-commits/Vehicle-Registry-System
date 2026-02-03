#include <iostream>
#include <string>
using namespace std;

// ------------------ BASE CLASS ------------------
class Vehicle
{
private:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicles;

    void setVehicle()
    {
        cout << "Enter Vehicle ID: ";
        cin >> vehicleID;
        cout << "Enter Manufacturer: ";
        cin >> manufacturer;
        cout << "Enter Model: ";
        cin >> model;
        cout << "Enter Year: ";
        cin >> year;
    }

    virtual void VehicleDisplay()
    {
        cout << "\nID: " << vehicleID;
        cout << "\nManufacturer: " << manufacturer;
        cout << "\nModel: " << model;
        cout << "\nYear: " << year;
    }

    int getVehicle()
    {
        return vehicleID;
    }
};

int Vehicle::totalVehicles = 0;

//  ------------------ DERIVED CLASSES ------------------

// Single Inheritance
class Car : public Vehicle
{
private:
    string fuelType;

public:
    void setCar()
    {
        setVehicle();
        cout << "Enter Fuel Type: ";
        cin >> fuelType;
    }

    void VehicleDisplay() override
    {
        Vehicle::VehicleDisplay();
        cout << "\nFuel Type: " << fuelType << endl;
    }
};

// Multilevel Inheritance
class ElectricCar : public Car
{
private:
    int batteryCapacity;

public:
    void setElectricCar()
    {
        setCar();
        cout << "Enter Battery Capacity (kWh): ";
        cin >> batteryCapacity;
    }

    void VehicleDisplay()
    {
        Car::VehicleDisplay();
        cout << "Battery Capacity: " << batteryCapacity << " kWh" << endl;
    }
};

// Multiple Inheritance
class Aircraft
{
private:
    int flightRange;

public:
    void setAircraft()
    {
        cout << "Enter Flight Range: ";
        cin >> flightRange;
    }

    void displayAircraft()
    {
        cout << "Flight Range: " << flightRange << " km" << endl;
    }
};

// Multiple Inheritance
class FlyingCar : public Car, public Aircraft
{
public:
    void setFlyingCar()
    {
        setCar();
        setAircraft();
    }

    void VehicleDisplay()
    {
        Car::VehicleDisplay();
        displayAircraft();
    }
};

// Multilevel Inheritance
class SportsCar : public ElectricCar
{
private:
    int topSpeed;

public:
    void setSportsCar()
    {
        setElectricCar();
        cout << "Enter Top Speed: ";
        cin >> topSpeed;
    }

    void VehicleDisplay() override
    {
        ElectricCar::VehicleDisplay();
        cout << "Top Speed: " << topSpeed << " km/h" << endl;
    }
};

// Hierarchical Inheritance
class Sedan : public Car
{
public:
    void setSedan()
    {
        setCar();
    }
};

// Hierarchical Inheritance
class SUV : public Car
{
public:
    void setSUV()
    {
        setCar();
    }
};

// ------------------ VEHICLE REGISTRY ------------------
class VehicleRegistry
{
    Vehicle *vehicles[50];
    int count;

public:
    VehicleRegistry()
    {
        count = 0;
    }

    void addVehicle()
    {
        int choice;
        cout << "\n1. Car\n2. Electric Car\n3. Aircraft\n4. Flying Car\n5. Sports Car\n6. Sedan\n7. SUV\n";
        cout << "Choose vehicle type: ";
        cin >> choice;

        if (choice == 1)
        {
            Car *c = new Car();
            c->setCar();
            vehicles[count++] = c;
        }
        else if (choice == 2)
        {
            ElectricCar *e = new ElectricCar();
            e->setElectricCar();
            vehicles[count++] = e;
        }
        else if (choice == 3)
        {
            Aircraft *a = new Aircraft();
            a->setAircraft();
            a->displayAircraft();
        }
        else if (choice == 4)
        {
            FlyingCar *f = new FlyingCar();
            f->setFlyingCar();
            vehicles[count++] = f;
        }
        else if (choice == 5)
        {
            SportsCar *s = new SportsCar();
            s->setSportsCar();
            vehicles[count++] = s;
        }
        else if (choice == 6)
        {
            Sedan *sd = new Sedan();
            sd->setSedan();
            vehicles[count++] = sd;
        }
        else if (choice == 7)
        {
            SUV *su = new SUV();
            su->setSUV();
            vehicles[count++] = su;
        }
        else if (choice != 7)
        {
            cout << "Invalid Car!" << endl;
        }
    }

    void displayAll()
    {
        for (int i = 0; i < count; i++)
        {
            vehicles[i]->VehicleDisplay();
            cout << endl;
        }
    }

    void searchByID()
    {
        int id;
        cout << "Enter Vehicle ID to search: ";
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (vehicles[i]->getVehicle() == id)
            {
                vehicles[i]->VehicleDisplay();
                return;
            }
        }
        cout << "Vehicle not found!" << endl;
    }
};

// ------------------ MAIN FUNCTION ------------------
int main()
{
    VehicleRegistry vr;
    int choice;

    do
    {
        cout << "\n-------- VEHICLE REGISTRY MENU --------";
        cout << "\n1. Add Vehicle";
        cout << "\n2. View All Vehicles";
        cout << "\n3. Search Vehicle by ID";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            vr.addVehicle();
            break;
        case 2:
            vr.displayAll();
            break;
        case 3:
            vr.searchByID();
            break;
        case 4:
            cout << "Thank You For Vehicle Registry!" << endl;
            break;
        default:
            cout << "Invalid Choice!";
        }

    } while (choice != 4);

    return 0;
}