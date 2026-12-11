#pragma once

#include "components/Car.hpp"

#include <string_view>

struct FeatureDetails {
    const char* id;
    const char* name;
    const char* className;
    const char* category;
    const char* description;
    const char* icon;
    int cost;
};

// Adds one option to a wrapped car while keeping the same interface.
class CarDecorator : public Car {
public:
    explicit CarDecorator(CarPtr car);
    std::string getDescription() const override;
    int getCost() const override;
    const Car& wrappedCar() const;
    virtual const FeatureDetails& details() const = 0;
    static bool removeFrom(CarPtr& car, std::string_view id);

private:
    CarPtr wrapped_;
};
