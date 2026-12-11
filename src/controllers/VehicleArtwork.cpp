#include "controllers/VehicleArtwork.hpp"
#include "controllers/StudioPhoto.hpp"
#include "models/Catalog.hpp"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QTransform>

#include <algorithm>
#include <cmath>

namespace {
const QJsonObject& regions() {
    static const QJsonObject data = [] {
        QFile file(QStringLiteral(":/autoconfig/assets/cars/preview-regions.json"));
        if (!file.open(QIODevice::ReadOnly)) {
            return QJsonObject{};
        }
        return QJsonDocument::fromJson(file.readAll()).object();
    }();
    return data;
}

QPolygonF polygon(const QJsonArray& coordinates) {
    QPolygonF result;
    for (const auto& coordinate : coordinates) {
        const auto pair = coordinate.toArray();
        result.append({pair.at(0).toDouble(), pair.at(1).toDouble()});
    }
    return result;
}

QRectF rect(const QJsonArray& coordinates) {
    return {coordinates.at(0).toDouble(), coordinates.at(1).toDouble(),
            coordinates.at(2).toDouble(), coordinates.at(3).toDouble()};
}

QImage finishImage(const char* name) {
    return QImage(QStringLiteral(":/autoconfig/assets/cars/finishes/%1.png").arg(QLatin1String(name)));
}

class SurfaceTexture {
public:
    explicit SurfaceTexture(const char* name)
        : texture_(finishImage(name).convertToFormat(QImage::Format_Grayscale8)) {
        double sum = 0;
        for (int y = 0; y < texture_.height(); ++y) {
            const auto* row = texture_.constScanLine(y);
            for (int x = 0; x < texture_.width(); ++x) {
                sum += row[x];
            }
        }
        if (!texture_.isNull()) {
            mean_ = static_cast<float>(sum / (255.0 * texture_.width() * texture_.height()));
        }
    }

    float detail(int x, int y) const {
        if (texture_.isNull()) {
            return 0.f;
        }
        // Mirror at tile boundaries to keep transitions continuous.
        const auto reflected = [](int position, int size) {
            const int tile = position % (size * 2);
            return tile < size ? tile : size * 2 - tile - 1;
        };
        const auto* row = texture_.constScanLine(reflected(y, texture_.height()));
        return row[reflected(x, texture_.width())] / 255.f - mean_;
    }

private:
    QImage texture_;
    float mean_ = 0.f;
};

QRgb blend(QRgb original, const QColor& tint, float opacity) {
    const auto channel = [opacity](int before, int after) {
        return static_cast<int>(before + (after - before) * opacity + .5f);
    };
    return qRgb(channel(qRed(original), tint.red()), channel(qGreen(original), tint.green()),
                channel(qBlue(original), tint.blue()));
}

float softCoverage(const QImage& mask, int x, int y) {
    const auto alpha = [&mask](int x, int y) {
        if (!mask.rect().contains(x, y)) {
            return 0;
        }
        const auto* row = reinterpret_cast<const QRgb*>(mask.constScanLine(y));
        return qAlpha(row[x]);
    };
    // Feather the edge to keep photographed seams from looking hard-painted.
    const int center = alpha(x, y);
    const int cardinal = alpha(x - 3, y) + alpha(x + 3, y) + alpha(x, y - 3) + alpha(x, y + 3);
    if (center == 255 && cardinal == 4 * 255) {
        return 1.f;
    }
    const int diagonal = alpha(x - 3, y - 3) + alpha(x + 3, y - 3)
        + alpha(x - 3, y + 3) + alpha(x + 3, y + 3);
    return (4 * center + 2 * cardinal + diagonal) / (16.f * 255.f);
}

template<typename Shade>
void applySurface(QImage& image, const QPolygonF& shape, Shade shade) {
    const QRect bounds = shape.boundingRect().toAlignedRect().adjusted(-3, -3, 3, 3).intersected(image.rect());
    if (shape.isEmpty() || bounds.isEmpty()) {
        return;
    }
    QImage mask(bounds.size(), QImage::Format_ARGB32_Premultiplied);
    mask.fill(Qt::transparent);
    {
        QPainter painter(&mask);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.translate(-bounds.topLeft());
        painter.setPen(Qt::NoPen);
        painter.setBrush(Qt::white);
        painter.drawPolygon(shape);
    }
    for (int y = 0; y < bounds.height(); ++y) {
        auto* pixels = reinterpret_cast<QRgb*>(image.scanLine(bounds.top() + y)) + bounds.left();
        for (int x = 0; x < bounds.width(); ++x) {
            const float opacity = softCoverage(mask, x, y);
            if (opacity > 0.f) {
                pixels[x] = shade(pixels[x], opacity, x + bounds.left(), y + bounds.top());
            }
        }
    }
}

void tintUpholstery(QImage& image, const QJsonArray& surfaces, qreal scale) {
    static const SurfaceTexture grain("leather-grain");
    const QTransform transform = QTransform::fromScale(scale, scale);
    for (const auto& surface : surfaces) {
        applySurface(image, transform.map(polygon(surface.toArray())), [](QRgb original, float opacity, int x, int y) {
            const float light = qGray(original) / 255.f;
            const float texture = grain.detail(x, y + x / 8);
            const float exposed = std::clamp(light * 2.16f + texture * .24f + .055f, 0.f, .84f);
            const float highlight = std::max(0.f, light - .38f) * .36f;
            const auto tinted = QColor::fromRgbF(.89f * exposed + highlight,
                                                .54f * exposed + highlight,
                                                .34f * exposed + highlight);
            return blend(original, tinted, .85f * opacity);
        });
    }
}

void carbonTrim(QImage& image, const QPolygonF& shape) {
    static const SurfaceTexture carbon("carbon-weave");
    applySurface(image, shape, [](QRgb original, float opacity, int x, int y) {
        const float light = qGray(original) / 255.f;
        const float weave = carbon.detail(x + y / 4, y + x / 8);
        const float sheen = std::clamp(light * .44f + weave * (.16f + .18f * light) + .025f,
                                       .022f, .34f);
        return blend(original, QColor::fromRgbF(sheen, sheen * 1.04f, sheen * 1.09f), .85f * opacity);
    });
}

void repaint(QImage& image, const QString& model, const QColor& finish, const QJsonObject& view, qreal scale) {
    const float originalHue = model == "mustang" ? .606f : model == "m4" ? .43f : .986f;
    QPainterPath protectedLights;
    for (const auto& area : view.value("protected").toArray()) {
        protectedLights.addPolygon(QTransform::fromScale(scale, scale).map(polygon(area.toArray())));
        protectedLights.closeSubpath();
    }
    for (int y = 0; y < image.height(); ++y) {
        auto* pixels = reinterpret_cast<QRgb*>(image.scanLine(y));
        for (int x = 0; x < image.width(); ++x) {
            const auto original = QColor::fromRgb(pixels[x]);
            const float hue = original.hsvHueF();
            const float chroma = original.hsvSaturationF();
            const float value = original.valueF();
            const float delta = std::abs(hue - originalHue);
            const float distance = std::min(delta, 1.f - delta);
            if (hue < 0.f || distance >= .14f || chroma <= .16f || value <= .11f ||
                (!protectedLights.isEmpty() && protectedLights.contains(QPointF(x, y)))) {
                continue;
            }
            const float weight = std::clamp((.14f - distance) * 19.f, 0.f, 1.f)
                * std::clamp((chroma - .16f) * 5.6f, 0.f, 1.f);
            float exposure = value * (.89f + .31f * finish.valueF());
            if (finish.valueF() < .24f) {
                exposure = value * .56f + .016f;
            } else if (finish.hsvSaturationF() < .13f && finish.valueF() > .8f) {
                exposure = .18f + value * 1.25f;
            }
            const auto tint = QColor::fromHsvF(std::max(0.f, finish.hsvHueF()),
                                               chroma * finish.hsvSaturationF(),
                                               std::clamp(exposure, 0.f, 1.f));
            pixels[x] = blend(pixels[x], tint, weight);
        }
    }
}

void stroke(QPainter& painter, const QPolygonF& line, const QColor& color, qreal width) {
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(color, width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPolyline(line);
}

void glassRoof(QPainter& painter, const QPolygonF& shape) {
    const QRectF bounds = shape.boundingRect();
    QLinearGradient glass(bounds.topLeft(), bounds.bottomLeft());
    glass.setColorAt(0, QColor("#465b6c"));
    glass.setColorAt(.32, QColor("#263743"));
    glass.setColorAt(1, QColor("#141a22"));
    painter.setBrush(glass);
    painter.setPen(QPen(QColor(14, 18, 22, 235), 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPolygon(shape);
    stroke(painter, QPolygonF(shape.mid(0, std::min<qsizetype>(shape.size(), 5))),
           QColor(185, 211, 229, 140), 1.2);
}

void wheel(QPainter& painter, const QJsonArray& shape, bool alloys, bool performance) {
    painter.save();
    painter.translate(shape.at(0).toDouble(), shape.at(1).toDouble());
    painter.rotate(shape.at(4).toDouble());
    painter.scale(shape.at(2).toDouble(), shape.at(3).toDouble());
    const QRectF rim(-1, -1, 2, 2);
    QPainterPath clip;
    clip.addEllipse(rim);
    painter.setClipPath(clip);
    if (alloys) {
        static const QImage face = finishImage("forged-wheel");
        painter.drawImage(rim, face);
        QLinearGradient shadow(-.62, -.87, .36, .89);
        shadow.setColorAt(0, QColor(12, 15, 20, 12));
        shadow.setColorAt(.51, QColor(10, 13, 17, 42));
        shadow.setColorAt(1, QColor(8, 10, 14, 95));
        painter.fillPath(clip, shadow);
    }
    if (performance) {
        QPainterPath caliper;
        caliper.moveTo(.44, -.48);
        caliper.quadTo(.70, -.46, .77, -.22);
        caliper.quadTo(.83, .05, .72, .32);
        caliper.lineTo(.56, .35);
        caliper.quadTo(.63, .03, .49, -.30);
        caliper.closeSubpath();
        painter.setPen(QPen(QColor(224, 91, 66, 188), .021));
        painter.setBrush(QColor(142, 39, 28, alloys ? 116 : 198));
        painter.drawPath(caliper);
    }
    painter.restore();
}

void navigation(QPainter& painter, const QRectF& screen) {
    painter.save();
    painter.translate(screen.topLeft());
    painter.scale(screen.width() / 100, screen.height() / 65);
    const QRectF panel(0, 0, 100, 65);
    QPainterPath outline;
    outline.addRoundedRect(panel, 4, 4);
    painter.setClipPath(outline);
    painter.fillRect(panel, QColor("#1a2638"));
    const QColor road("#4c6174");
    stroke(painter, {{0,53},{21,40},{44,42},{73,18},{103,20}}, road, 2);
    stroke(painter, {{11,-4},{19,19},{54,33},{63,66}}, road, 2);
    stroke(painter, {{-4,24},{27,21},{52,10},{66,-2}}, road, 1.4);
    stroke(painter, {{42,68},{55,51},{78,52},{102,40}}, road, 1.4);
    stroke(painter, {{4,52},{21,40},{44,42},{73,18},{88,19}}, QColor("#70d9ea"), 3);
    painter.setBrush(QColor("#d5f5ff"));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(QPointF(88, 19), 3, 3);
    painter.restore();
}

void speaker(QPainter& painter, const QJsonArray& shape) {
    static const QImage mesh = finishImage("speaker-mesh");
    painter.save();
    painter.translate(shape.at(0).toDouble(), shape.at(1).toDouble());
    painter.rotate(shape.at(4).toDouble());
    const qreal rx = shape.at(2).toDouble();
    const qreal ry = shape.at(3).toDouble();
    const QRectF bounds(-rx, -ry, rx * 2, ry * 2);
    QPainterPath inset;
    inset.addEllipse(bounds);
    painter.save();
    painter.setClipPath(inset);
    painter.drawImage(bounds, mesh);
    QLinearGradient shadow(0, -ry, 0, ry);
    shadow.setColorAt(0, QColor(210, 220, 225, 25));
    shadow.setColorAt(.38, QColor(19, 22, 26, 24));
    shadow.setColorAt(1, QColor(7, 9, 13, 156));
    painter.fillPath(inset, shadow);
    painter.restore();
    painter.setPen(QPen(QColor(100, 106, 114, 135), .65));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(inset);
    painter.restore();
}
}

QImage VehicleArtwork::render(const QString& model, const QString& view, const QString& paint,
                             const QStringList& activeOptions) {
    QImage image = StudioPhoto::load(model, view);
    if (image.isNull()) {
        return {};
    }
    const qreal scale = image.width() / qreal(StudioPhoto::referenceWidth);
    const QTransform textureCoordinates = QTransform::fromScale(scale, scale);
    const auto geometry = regions().value(model).toObject().value(view).toObject();
    const auto selected = [&activeOptions](const char* option) {
        return activeOptions.contains(QLatin1String(option));
    };
    const auto* finish = findPaint(paint.toStdString());
    const bool customColor = finish && paint != "factory";
    const QColor swatch(customColor ? finish->swatch : factorySwatch(model.toStdString()));
    if (view != "interior" && customColor) {
        repaint(image, model, swatch, geometry, scale);
    }
    if (view == "interior" && selected("leather")) {
        tintUpholstery(image, geometry.value("leather").toArray(), scale);
    }
    if (view != "interior" && selected("carbon")) {
        carbonTrim(image, textureCoordinates.map(polygon(geometry.value("carbon").toArray())));
    }

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.scale(scale, scale);
    if (view == "interior") {
        if (customColor) {
            const auto trim = polygon(geometry.value("trim").toArray());
            stroke(painter, trim, QColor(12, 15, 19, 180), 4.2);
            QColor finishAccent = swatch;
            finishAccent.setAlpha(205);
            stroke(painter, trim, finishAccent, 2.4);
            const auto mirror = polygon(geometry.value("mirror").toArray());
            painter.setPen(Qt::NoPen);
            painter.setBrush(finishAccent);
            painter.setOpacity(.76);
            painter.drawPolygon(mirror);
            painter.setOpacity(1);
        }
        if (selected("gps")) {
            navigation(painter, rect(geometry.value("screen").toArray()));
        }
        if (selected("audio")) {
            for (const auto& grille : geometry.value("speakers").toArray()) {
                speaker(painter, grille.toArray());
            }
        }
        if (selected("ambient")) {
            const auto path = polygon(geometry.value("ambient").toArray());
            stroke(painter, path, QColor(104, 78, 244, 32), 13);
            stroke(painter, path, QColor(131, 92, 248, 67), 7);
            stroke(painter, path, QColor(176, 135, 255, 210), 2.7);
            stroke(painter, path, QColor(235, 208, 255, 230), .85);
        }
    } else {
        if (selected("sunroof")) {
            glassRoof(painter, polygon(geometry.value("roof").toArray()));
        }
        const bool alloys = selected("wheels");
        const bool performance = selected("performance");
        if (alloys || performance) {
            for (const auto& shape : geometry.value("wheels").toArray()) {
                wheel(painter, shape.toArray(), alloys, performance);
            }
        }
    }
    painter.end();
    return image;
}
