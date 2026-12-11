#pragma once

#include <memory>
#include <string>

// Shared contract for factory products and decorated cars.
class Car {
public:
    virtual ~Car() = default;
    virtual std::string getDescription() const = 0;
    virtual int getCost() const = 0;
};

using CarPtr = std::unique_ptr<Car>;

// Base Chevrolet model.
class Corvette final : public Car {
public:
    static constexpr const char* name = "Chevrolet Corvette";
    static constexpr int basePrice = 70'000;
    std::string getDescription() const override { return name; }
    int getCost() const override { return basePrice; }
};

// Base Ford model.
class Mustang final : public Car {
public:
    static constexpr const char* name = "Ford Mustang";
    static constexpr int basePrice = 45'000;
    std::string getDescription() const override { return name; }
    int getCost() const override { return basePrice; }
};

// Base BMW model.
class BMWM4 final : public Car {
public:
    static constexpr const char* name = "BMW M4";
    static constexpr int basePrice = 80'000;
    std::string getDescription() const override { return name; }
    int getCost() const override { return basePrice; }
};
