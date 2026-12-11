#pragma once

#include "models/Configuration.hpp"

#include <QString>

namespace ConfigurationJson {
QString save(const QString& path, const Configuration& configuration);
QString load(const QString& path, Configuration& configuration);
}
