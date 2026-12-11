#pragma once

#include <QImage>
#include <QStringList>

namespace VehicleArtwork {
QImage render(const QString& model, const QString& view, const QString& paint,
              const QStringList& activeOptions);
}
