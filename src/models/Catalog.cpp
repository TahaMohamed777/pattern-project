#include "models/Catalog.hpp"
#include "decorators/Options.hpp"

#include <algorithm>
#include <utility>

namespace {
template<class T>
CarPtr wrapCar(CarPtr&& inner) {
    return std::make_unique<T>(std::move(inner));
}
}

const std::array<ModelEntry, 3>& models() {
    static const CorvetteFactory corvetteFactory;
    static const MustangFactory mustangFactory;
    static const BMWFactory bmwFactory;
    static const std::array<ModelEntry, 3> entries{{
        {"corvette", "Corvette", Corvette::name, Corvette::basePrice, 490, 194, "A low, mid-engine sports car with a driver-focused cockpit.",
         "Mid-engine", "6.2 L V8", "Rear-wheel drive", corvetteFactory},
        {"mustang", "Mustang", Mustang::name, Mustang::basePrice, 460, 155, "A long-hood grand tourer with the character of an American V8.",
         "Front-engine", "5.0 L V8", "Rear-wheel drive", mustangFactory},
        {"m4", "BMWM4", BMWM4::name, BMWM4::basePrice, 473, 155, "A performance coupe with a turbocharged inline-six and a sculpted profile.",
         "Front-engine", "3.0 L twin-turbo I6", "Rear-wheel drive", bmwFactory},
    }};
    return entries;
}

const std::array<FeatureEntry, 8>& features() {
    static const std::array<FeatureEntry, 8> entries{{
        {GPSDecorator::option, wrapCar<GPSDecorator>},
        {SunroofDecorator::option, wrapCar<SunroofDecorator>},
        {LeatherSeatsDecorator::option, wrapCar<LeatherSeatsDecorator>},
        {PremiumAudioDecorator::option, wrapCar<PremiumAudioDecorator>},
        {SportsWheelsDecorator::option, wrapCar<SportsWheelsDecorator>},
        {CarbonFiberDecorator::option, wrapCar<CarbonFiberDecorator>},
        {AmbientLightingDecorator::option, wrapCar<AmbientLightingDecorator>},
        {PerformanceDecorator::option, wrapCar<PerformanceDecorator>},
    }};
    return entries;
}

const std::array<PaintEntry, 9>& paints() {
    static const std::array<PaintEntry, 9> entries{{
        {"factory", "Studio finish", "#bd414c"},
        {"ice", "Glacier blue", "#6aa3cc"},
        {"amber", "Burnished gold", "#c78a43"},
        {"black", "Obsidian black", "#25262d"},
        {"snow", "Pearl white", "#ebe9e5"},
        {"graphite", "Graphite silver", "#8c929c"},
        {"crimson", "Crimson red", "#bd2535"},
        {"emerald", "Emerald green", "#298966"},
        {"violet", "Amethyst violet", "#7460a8"},
    }};
    return entries;
}

const ModelEntry* findModel(std::string_view id) {
    const auto& entries = models();
    const auto found = std::find_if(entries.begin(), entries.end(),
                                   [id](const auto& entry) { return entry.id == id; });
    return found == entries.end() ? nullptr : &*found;
}

const FeatureEntry* findFeature(std::string_view id) {
    const auto& entries = features();
    const auto found = std::find_if(entries.begin(), entries.end(),
                                   [id](const auto& entry) { return entry.details.id == id; });
    return found == entries.end() ? nullptr : &*found;
}

bool hasPaint(std::string_view id) {
    return findPaint(id) != nullptr;
}

const PaintEntry* findPaint(std::string_view id) {
    const auto& entries = paints();
    const auto found = std::find_if(entries.begin(), entries.end(),
                                   [id](const auto& entry) { return entry.id == id; });
    return found == entries.end() ? nullptr : &*found;
}

const char* factorySwatch(std::string_view model) {
    if (model == "mustang") {
        return "#426bce";
    }
    if (model == "m4") {
        return "#397a69";
    }
    return paints().front().swatch;
}
