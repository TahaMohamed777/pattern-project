#include "models/ConfigurationJson.hpp"

#include <QCoreApplication>
#include <QFile>
#include <QTemporaryDir>

#include <iostream>
#include <stdexcept>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void writeFile(const QString& path, const QByteArray& bytes) {
    QFile file(path);
    require(file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size(), "Write invalid fixture");
}
}

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    try {
        QTemporaryDir directory;
        require(directory.isValid(), "Create temp directory");
        const auto file = directory.filePath(QStringLiteral("car.json"));
        Configuration saved;
        saved.selectModel("m4");
        saved.selectPaint("ice");
        saved.setFeature("audio", true);
        saved.setFeature("gps", true);
        require(ConfigurationJson::save(file, saved).isEmpty(), "Save JSON");

        Configuration loaded;
        require(ConfigurationJson::load(file, loaded).isEmpty(), "Load JSON");
        require(loaded.data().model == "m4" && loaded.data().paint == "ice" &&
                loaded.data().features == saved.data().features, "Saved state round trip");
        require(loaded.vehicle().getCost() == 82'700 && loaded.chain()[1].className == "PremiumAudioDecorator",
                "Rebuild the saved order and price");

        for (const auto* invalid : {
                 "{",
                 R"({"version":2,"model":"m4","paint":"factory","features":[]})",
                 R"({"version":1,"model":"m4","paint":"factory","features":["audio","audio"]})",
                 R"({"version":1,"model":"m4","paint":"unknown","features":[]})",
                 R"({"version":1,"model":"m4","paint":"factory","features":[9]})",
             }) {
            writeFile(file, invalid);
            require(!ConfigurationJson::load(file, loaded).isEmpty(), "Reject invalid file");
            require(loaded.vehicle().getCost() == 82'700 && loaded.data().paint == "ice",
                    "Preserve in-memory configuration on failure");
        }
        require(!ConfigurationJson::save(directory.filePath(QStringLiteral("missing/car.json")), loaded).isEmpty(),
                "Report save errors");
        std::cout << "Passed JSON round trip and invalid-file tests.\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
