#pragma once

#include <QImage>
#include <QString>

namespace StudioPhoto {
inline constexpr int referenceWidth = 762;
QImage load(const QString& model, const QString& view);
}
