#pragma once

#include "decorators/CarDecorator.hpp"

class GPSDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"gps", "GPS Navigation", "GPSDecorator",
        "Technology", "Built-in route guidance and live map display.", "navigation", 1'200};
    const FeatureDetails& details() const override { return option; }
};

class SunroofDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"sunroof", "Panoramic Sunroof", "SunroofDecorator",
        "Exterior", "A wide glass roof that brings more light into the cabin.", "roof", 2'500};
    const FeatureDetails& details() const override { return option; }
};

class LeatherSeatsDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"leather", "Leather Seats", "LeatherSeatsDecorator",
        "Interior", "Leather upholstery with a tailored finish.", "seat", 1'800};
    const FeatureDetails& details() const override { return option; }
};

class PremiumAudioDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"audio", "Premium Audio System", "PremiumAudioDecorator",
        "Technology", "An upgraded multi-speaker sound system.", "audio", 1'500};
    const FeatureDetails& details() const override { return option; }
};

class SportsWheelsDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"wheels", "Sports Wheels", "SportsWheelsDecorator",
        "Exterior", "A lighter performance-oriented alloy wheel set.", "wheel", 2'000};
    const FeatureDetails& details() const override { return option; }
};

class CarbonFiberDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"carbon", "Carbon Fiber Package", "CarbonFiberDecorator",
        "Exterior", "Carbon fiber accents for the exterior.", "layers", 3'500};
    const FeatureDetails& details() const override { return option; }
};

class AmbientLightingDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"ambient", "Ambient Interior Lighting", "AmbientLightingDecorator",
        "Interior", "Accent lighting along the cabin and door trim.", "lighting", 800};
    const FeatureDetails& details() const override { return option; }
};

class PerformanceDecorator final : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    static constexpr FeatureDetails option{"performance", "Performance Package", "PerformanceDecorator",
        "Performance", "Track-focused suspension, brakes and cooling upgrades.", "performance", 5'000};
    const FeatureDetails& details() const override { return option; }
};
