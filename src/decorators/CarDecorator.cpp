#include "decorators/CarDecorator.hpp"

#include <stdexcept>
#include <utility>

CarDecorator::CarDecorator(CarPtr car) : wrapped_(std::move(car)) {
    if (!wrapped_) {
        throw std::invalid_argument("A decorator needs a car to wrap.");
    }
}

std::string CarDecorator::getDescription() const {
    return wrapped_->getDescription() + " + " + details().name;
}

int CarDecorator::getCost() const {
    return wrapped_->getCost() + details().cost;
}

const Car& CarDecorator::wrappedCar() const {
    return *wrapped_;
}

// Replace the matching wrapper with the car it owns, even inside the chain.
bool CarDecorator::removeFrom(CarPtr& car, std::string_view id) {
    auto* owner = &car;
    while (auto* decorator = dynamic_cast<CarDecorator*>(owner->get())) {
        if (id == decorator->details().id) {
            auto inner = std::move(decorator->wrapped_);
            *owner = std::move(inner);
            return true;
        }
        owner = &decorator->wrapped_;
    }
    return false;
}
