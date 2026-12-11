#include "controllers/StudioPhoto.hpp"

#include <QCache>
#include <QMutex>

#include <algorithm>
#include <cmath>

namespace {
QRgb softenShadows(QRgb pixel, QRgb left, QRgb right, QRgb top, QRgb bottom) {
    const float luminance = qGray(pixel);
    const float nearby = (qGray(left) + qGray(right) + qGray(top) + qGray(bottom)) * .25f;
    const float edge = luminance - nearby;
    const float detail = std::abs(edge) > 2.f ? std::clamp(edge * .21f, -9.f, 9.f) : 0.f;
    const float fill = luminance * (255.f - luminance) * .00062f;
    const auto channel = [detail, fill](int value) {
        return std::clamp(static_cast<int>(value + detail + fill + .5f), 0, 255);
    };
    return qRgb(channel(qRed(pixel)), channel(qGreen(pixel)), channel(qBlue(pixel)));
}

QImage polish(const QImage& original) {
    const auto source = original.convertToFormat(QImage::Format_RGB32);
    QImage result(source.size(), QImage::Format_RGB32);
    for (int y = 0; y < source.height(); ++y) {
        const auto* row = reinterpret_cast<const QRgb*>(source.constScanLine(y));
        const auto* top = reinterpret_cast<const QRgb*>(source.constScanLine(std::max(0, y - 1)));
        const auto* bottom = reinterpret_cast<const QRgb*>(source.constScanLine(std::min(y + 1, source.height() - 1)));
        auto* output = reinterpret_cast<QRgb*>(result.scanLine(y));
        for (int x = 0; x < source.width(); ++x) {
            output[x] = softenShadows(row[x], row[std::max(0, x - 1)],
                                      row[std::min(x + 1, source.width() - 1)], top[x], bottom[x]);
        }
    }
    return result;
}

// Cubic filtering retains fine edges better than stretching the source in QML.
QRgb cubicPixel(QRgb a, QRgb b, QRgb c, QRgb d, bool late) {
    const auto blend = [late](int a, int b, int c, int d) {
        const int result = late ? (-3 * a + 29 * b + 111 * c - 9 * d)
                                : (-9 * a + 111 * b + 29 * c - 3 * d);
        return std::clamp((result + 64) / 128, 0, 255);
    };
    return qRgb(blend(qRed(a), qRed(b), qRed(c), qRed(d)),
                blend(qGreen(a), qGreen(b), qGreen(c), qGreen(d)),
                blend(qBlue(a), qBlue(b), qBlue(c), qBlue(d)));
}

QImage doubleResolution(const QImage& source) {
    const int width = source.width();
    const int height = source.height();
    QImage horizontal(width * 2, height, QImage::Format_RGB32);
    for (int y = 0; y < height; ++y) {
        const auto* row = reinterpret_cast<const QRgb*>(source.constScanLine(y));
        auto* dest = reinterpret_cast<QRgb*>(horizontal.scanLine(y));
        const auto color = [row, width](int x) { return row[std::clamp(x, 0, width - 1)]; };
        for (int x = 0; x < width * 2; ++x) {
            const bool late = x % 2 == 0;
            const int cell = x / 2 - (late ? 1 : 0);
            dest[x] = cubicPixel(color(cell - 1), color(cell), color(cell + 1), color(cell + 2), late);
        }
    }
    QImage result(width * 2, height * 2, QImage::Format_RGB32);
    const auto row = [&horizontal, height](int y) {
        return reinterpret_cast<const QRgb*>(horizontal.constScanLine(std::clamp(y, 0, height - 1)));
    };
    for (int y = 0; y < height * 2; ++y) {
        const bool late = y % 2 == 0;
        const int cell = y / 2 - (late ? 1 : 0);
        const auto* a = row(cell - 1);
        const auto* b = row(cell);
        const auto* c = row(cell + 1);
        const auto* d = row(cell + 2);
        auto* dest = reinterpret_cast<QRgb*>(result.scanLine(y));
        for (int x = 0; x < result.width(); ++x) {
            dest[x] = cubicPixel(a[x], b[x], c[x], d[x], late);
        }
    }
    return result;
}
}

QImage StudioPhoto::load(const QString& model, const QString& view) {
    static QMutex mutex;
    static QCache<QString, QImage> frames(6);
    const QString name = model + "-" + view;
    QMutexLocker lock(&mutex);
    if (const auto* cached = frames.object(name)) {
        return *cached;
    }
    QImage original(QStringLiteral(":/autoconfig/assets/cars/%1.jpg").arg(name));
    if (original.isNull()) {
        return {};
    }
    QImage enhanced = polish(original);
    if (original.width() < referenceWidth * 2) {
        enhanced = doubleResolution(enhanced);
    }
    frames.insert(name, new QImage(enhanced));
    return enhanced;
}
