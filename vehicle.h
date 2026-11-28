#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>

enum RoadType {
    INTERSTATE_ROAD,
    HIGHWAY_ROAD,
    URBAN_ROAD,
    SCHOOL_ROAD
};

class Vehicle {
protected:
    const std::string plateNumber;
    std::string color, model;
    double speedKPH{};
    bool isViolating = false;

public:
    Vehicle(const std::string& pl, const std::string& cl, const std::string& md);
    virtual ~Vehicle() = 0;

    void setIsViolating(bool status);
    void setSpeedKPH(double speed);

    virtual double getSpeedLimit() const = 0;
    void speedcheck();

    bool getIsViolating() const {
        return isViolating;
    }

    double getSpeedKPH() const {
        return speedKPH;
    }

    const std::string& getPlate() const {
        return plateNumber;
    }

    const std::string& getModel() const {
        return model;
    }

    const std::string& getColor() const {
        return color;
    }
};

class HeavyGoodsVehicle : public Vehicle {
    double speedLimitKPH{};
    RoadType roadType;

public:
    HeavyGoodsVehicle(const std::string& pl, const std::string& cl, const std::string& md, RoadType rt);
    void setSpeedLimit();
    double getSpeedLimit() const override;
};

class PassengerVehicle : public Vehicle {
    double speedLimitKPH{};
    RoadType roadType;

public:
    PassengerVehicle(const std::string& pl, const std::string& cl, const std::string& md, RoadType rt);
    void setSpeedLimit();
    double getSpeedLimit() const override;
};

class Bus : public Vehicle {
    double speedLimitKPH{};
    RoadType roadType;

public:
    Bus(const std::string& pl, const std::string& cl, const std::string& md, RoadType rt);
    void setSpeedLimit();
    double getSpeedLimit() const override;
};

#endif
