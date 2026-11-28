#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include "vehicle.h"

using std::ifstream;
using std::string;
using std::cout;
using std::endl;

// -------------------------------------------------------
// Vehicle base class
// -------------------------------------------------------

Vehicle::Vehicle(const std::string& pl,
                 const std::string& cl,
                 const std::string& md)
    : plateNumber(pl),
      color(cl),
      model(md)
{
}

Vehicle::~Vehicle() {}

void Vehicle::setIsViolating(bool status) {
    isViolating = status;
}

void Vehicle::setSpeedKPH(double speed) {
    speedKPH = speed;
}

void Vehicle::speedcheck() {
    isViolating = (speedKPH > getSpeedLimit());
}

// -------------------------------------------------------
// HeavyGoodsVehicle
// -------------------------------------------------------

HeavyGoodsVehicle::HeavyGoodsVehicle(
    const std::string& pl,
    const std::string& cl,
    const std::string& md,
    RoadType rt
)
    : Vehicle(pl, cl, md),
      roadType(rt)
{
    setSpeedLimit();
}

void HeavyGoodsVehicle::setSpeedLimit() {

    switch (roadType) {

        case INTERSTATE_ROAD:
            speedLimitKPH = 100;
            break;

        case HIGHWAY_ROAD:
            speedLimitKPH = 80;
            break;

        case URBAN_ROAD:
            speedLimitKPH = 50;
            break;

        case SCHOOL_ROAD:
            speedLimitKPH = 40;
            break;
    }
}

double HeavyGoodsVehicle::getSpeedLimit() const {
    return speedLimitKPH;
}

// -------------------------------------------------------
// PassengerVehicle
// -------------------------------------------------------

PassengerVehicle::PassengerVehicle(
    const std::string& pl,
    const std::string& cl,
    const std::string& md,
    RoadType rt
)
    : Vehicle(pl, cl, md),
      roadType(rt)
{
    setSpeedLimit();
}

void PassengerVehicle::setSpeedLimit() {

    switch (roadType) {

        case INTERSTATE_ROAD:
            speedLimitKPH = 120;
            break;

        case HIGHWAY_ROAD:
            speedLimitKPH = 100;
            break;

        case URBAN_ROAD:
            speedLimitKPH = 60;
            break;

        case SCHOOL_ROAD:
            speedLimitKPH = 50;
            break;
    }
}

double PassengerVehicle::getSpeedLimit() const {
    return speedLimitKPH;
}

// -------------------------------------------------------
// Bus
// -------------------------------------------------------

Bus::Bus(
    const std::string& pl,
    const std::string& cl,
    const std::string& md,
    RoadType rt
)
    : Vehicle(pl, cl, md),
      roadType(rt)
{
    setSpeedLimit();
}

void Bus::setSpeedLimit() {

    switch (roadType) {

        case INTERSTATE_ROAD:
            speedLimitKPH = 80;
            break;

        case HIGHWAY_ROAD:
            speedLimitKPH = 60;
            break;

        case URBAN_ROAD:
            speedLimitKPH = 40;
            break;

        case SCHOOL_ROAD:
            speedLimitKPH = 40;
            break;
    }
}

double Bus::getSpeedLimit() const {
    return speedLimitKPH;
}

// -------------------------------------------------------
// main
// -------------------------------------------------------

int main() {

    try {

        ifstream file("data.txt");

        if (!file.is_open()) {
            throw std::runtime_error("Could not open data.txt");
        }

        int recordCount = 0;
        string line;

        while (getline(file, line)) {
            if (!line.empty()) {
                recordCount++;
            }
        }

        file.clear();
        file.seekg(0);

        Vehicle** vehicles = new Vehicle*[recordCount];

        // Initialize all pointers to nullptr so cleanup is safe
        for (int i = 0; i < recordCount; i++) {
            vehicles[i] = nullptr;
        }

        string type;
        string plate;
        string color;
        string model;

        double speed;
        int roadInt;

        for (int i = 0; i < recordCount; i++) {

            if (!(file >> type >> plate >> color >> model >> speed >> roadInt)) {
                throw std::runtime_error("Malformed record in data.txt at entry " + std::to_string(i + 1));
            }

            RoadType roadType =
                static_cast<RoadType>(roadInt);

            if (type == "HGV") {

                vehicles[i] =
                    new HeavyGoodsVehicle(
                        plate,
                        color,
                        model,
                        roadType
                    );
            }

            else if (type == "PASS") {

                vehicles[i] =
                    new PassengerVehicle(
                        plate,
                        color,
                        model,
                        roadType
                    );
            }

            else if (type == "BUS") {

                vehicles[i] =
                    new Bus(
                        plate,
                        color,
                        model,
                        roadType
                    );
            }

            else {
                cout << "Unknown vehicle type: " << type << endl;
                continue;
            }

            vehicles[i]->setSpeedKPH(speed);
            vehicles[i]->speedcheck();
        }

        file.close();

        cout << "Violating Vehicles:\n\n";

        for (int i = 0; i < recordCount; i++) {

            if (vehicles[i] != nullptr &&
                vehicles[i]->getIsViolating()) {

                cout << "Plate: "
                     << vehicles[i]->getPlate()
                     << endl;

                cout << "Model: "
                     << vehicles[i]->getModel()
                     << endl;

                cout << "Color: "
                     << vehicles[i]->getColor()
                     << endl;

                cout << "Speed: "
                     << vehicles[i]->getSpeedKPH()
                     << " km/h" << endl;

                cout << "Limit: "
                     << vehicles[i]->getSpeedLimit()
                     << " km/h" << endl;

                cout << "-------------------------------\n";
            }
        }

        for (int i = 0; i < recordCount; i++) {
            delete vehicles[i];
        }

        delete[] vehicles;

    }

    catch (const std::runtime_error& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }

    catch (const std::bad_alloc& e) {
        cout << "Memory allocation failed: " << e.what() << endl;
        return 1;
    }

    return 0;
}
