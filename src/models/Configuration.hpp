#pragma once

#include "models/Catalog.hpp"

#include <vector>

struct ConfigurationData {
    std::string model{"corvette"};
    std::string paint{"factory"};
    std::vector<std::string> features;
};

struct ChainStep {
    std::string className;
    std::string label;
    int addedCost;
    int total;
};

class Configuration {
public:
    Configuration();
    explicit Configuration(const ModelEntry& model);
    const ConfigurationData& data() const;
    const Car& vehicle() const;
    const Car& baseVehicle() const;
    const ModelEntry& model() const;
    bool hasFeature(std::string_view id) const;
    bool selectModel(std::string_view id);
    bool selectPaint(std::string_view id);
    bool setFeature(std::string_view id, bool enabled);
    bool replace(ConfigurationData next);
    void reset();
    std::vector<ChainStep> chain() const;

private:
    ConfigurationData data_;
    CarPtr car_;
};
