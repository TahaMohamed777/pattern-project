#include "models/ConfigurationJson.hpp"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

#include <utility>

QString ConfigurationJson::save(const QString& path, const Configuration& configuration) {
    const auto& data = configuration.data();
    QJsonArray options;
    for (const auto& option : data.features) {
        options.append(QString::fromStdString(option));
    }
    const QJsonObject object{
        {"version", 1},
        {"model", QString::fromStdString(data.model)},
        {"paint", QString::fromStdString(data.paint)},
        {"features", options},
    };
    const auto bytes = QJsonDocument(object).toJson(QJsonDocument::Indented);
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        return QStringLiteral("Could not save the configuration. %1").arg(file.errorString());
    }
    return {};
}

QString ConfigurationJson::load(const QString& path, Configuration& configuration) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return QStringLiteral("Could not open the configuration. %1").arg(file.errorString());
    }
    constexpr auto maxBytes = 64 * 1024;
    const auto bytes = file.read(maxBytes + 1);
    if (bytes.size() > maxBytes || file.error() != QFileDevice::NoError) {
        return QStringLiteral("The configuration file is too large or could not be read.");
    }
    QJsonParseError parseError;
    const auto document = QJsonDocument::fromJson(bytes, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        return QStringLiteral("Choose a valid AutoConfig JSON file.");
    }
    const auto object = document.object();
    const auto model = object.value("model");
    const auto paint = object.value("paint");
    const auto options = object.value("features");
    if (object.value("version").toDouble() != 1 || !model.isString() || !paint.isString() ||
        !options.isArray() || options.toArray().size() > static_cast<qsizetype>(features().size())) {
        return QStringLiteral("The configuration format or version is unsupported.");
    }
    ConfigurationData next{model.toString().toStdString(), paint.toString().toStdString(), {}};
    for (const auto& option : options.toArray()) {
        if (!option.isString()) {
            return QStringLiteral("All selected features must be saved as feature IDs.");
        }
        next.features.push_back(option.toString().toStdString());
    }
    if (!configuration.replace(std::move(next))) {
        return QStringLiteral("The file contains an unknown model, paint, or feature, or a duplicate feature.");
    }
    return {};
}
