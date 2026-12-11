#include "models/Configuration.hpp"

#include <algorithm>
#include <unordered_set>
#include <utility>

Configuration::Configuration() : Configuration(models().front()) {}

// Start a fresh build through the selected catalog factory.
Configuration::Configuration(const ModelEntry& model)
    : data_{model.id, "factory", {}}, car_(model.factory.createCar()) {}

const ConfigurationData& Configuration::data() const {
    return data_;
}

const Car& Configuration::vehicle() const {
    return *car_;
}

// Follow the wrapped cars to read the base model already in use.
const Car& Configuration::baseVehicle() const {
    const Car* current = car_.get();
    while (const auto* decorator = dynamic_cast<const CarDecorator*>(current)) {
        current = &decorator->wrappedCar();
    }
    return *current;
}

const ModelEntry& Configuration::model() const {
    return *findModel(data_.model);
}

bool Configuration::hasFeature(std::string_view id) const {
    const auto& ids = data_.features;
    return std::find(ids.begin(), ids.end(), id) != ids.end();
}

bool Configuration::selectModel(std::string_view id) {
    auto next = data_;
    next.model = id;
    return replace(std::move(next));
}

bool Configuration::selectPaint(std::string_view id) {
    if (!hasPaint(id)) {
        return false;
    }
    data_.paint = id;
    return true;
}

bool Configuration::setFeature(std::string_view id, bool enabled) {
    const auto* feature = findFeature(id);
    if (!feature) {
        return false;
    }
    if (hasFeature(id) == enabled) {
        return true;
    }

    // Apply the option to the existing factory product and keep the other wrappers.
    auto next = data_.features;
    if (enabled) {
        next.emplace_back(id);
        car_ = feature->wrap(std::move(car_));
    } else {
        next.erase(std::remove(next.begin(), next.end(), id), next.end());
        if (!CarDecorator::removeFrom(car_, id)) {
            return false;
        }
    }
    data_.features = std::move(next);
    return true;
}

bool Configuration::replace(ConfigurationData next) {
    const auto* selected = findModel(next.model);
    if (!selected || !hasPaint(next.paint)) {
        return false;
    }
    // Create the base product through the selected factory, then wrap it.
    auto car = selected->factory.createCar();
    std::unordered_set<std::string> seen;
    for (const auto& id : next.features) {
        const auto* feature = findFeature(id);
        if (!feature || !seen.insert(id).second) {
            return false;
        }
        car = feature->wrap(std::move(car));
    }
    data_ = std::move(next);
    car_ = std::move(car);
    return true;
}

void Configuration::reset() {
    replace({});
}

std::vector<ChainStep> Configuration::chain() const {
    std::vector<ChainStep> result;
    const Car* current = car_.get();
    while (const auto* decorator = dynamic_cast<const CarDecorator*>(current)) {
        const auto& detail = decorator->details();
        result.push_back({detail.className, detail.name, detail.cost, decorator->getCost()});
        current = &decorator->wrappedCar();
    }
    result.push_back({model().className, current->getDescription(), current->getCost(), current->getCost()});
    std::reverse(result.begin(), result.end());
    return result;
}
