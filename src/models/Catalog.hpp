#pragma once

#include "components/CarFactory.hpp"
#include "decorators/CarDecorator.hpp"

#include <array>
#include <string_view>

struct ModelEntry {
    const char* id;
    const char* className;
    const char* name;
    int basePrice;
    int horsepower;
    int topSpeedMph;
    const char* description;
    const char* layout;
    const char* engine;
    const char* drive;
    const CarFactory& factory;
};

struct FeatureEntry {
    const FeatureDetails& details;
    CarPtr (*wrap)(CarPtr&&);
};

struct PaintEntry {
    const char* id;
    const char* name;
    const char* swatch;
};

const std::array<ModelEntry, 3>& models();
const std::array<FeatureEntry, 8>& features();
const std::array<PaintEntry, 9>& paints();
const ModelEntry* findModel(std::string_view id);
const FeatureEntry* findFeature(std::string_view id);
bool hasPaint(std::string_view id);
const PaintEntry* findPaint(std::string_view id);
const char* factorySwatch(std::string_view model);
