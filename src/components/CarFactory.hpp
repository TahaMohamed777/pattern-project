#pragma once

#include "components/Car.hpp"

// Abstract creator. The configuration only depends on this interface.
class CarFactory {
public:
    virtual ~CarFactory() = default;
    virtual CarPtr createCar() const = 0;
    virtual const char* className() const = 0;
};

// Creates the Chevrolet product.
class CorvetteFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<Corvette>(); }
    const char* className() const override { return "CorvetteFactory"; }
};

// Creates the Ford product.
class MustangFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<Mustang>(); }
    const char* className() const override { return "MustangFactory"; }
};

// Creates the BMW product.
class BMWFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<BMWM4>(); }
    const char* className() const override { return "BMWFactory"; }
};
