#include "controllers/CarImageProvider.hpp"
#include "controllers/VehicleArtwork.hpp"
#include "models/Catalog.hpp"

CarImageProvider::CarImageProvider() : QQuickImageProvider(Image) {}

QImage CarImageProvider::requestImage(const QString& id, QSize* size, const QSize& requestedSize) {
    const auto fields = id.split('/');
    static const QStringList views{"front", "side", "rear", "interior"};
    if (fields.size() != 4 || !findModel(fields[0].toStdString()) ||
        !views.contains(fields[1]) || !hasPaint(fields[2].toStdString())) {
        return {};
    }

    const auto options = fields[3] == "-" ? QStringList{} : fields[3].split(',');
    for (const auto& option : options) {
        if (!findFeature(option.toStdString())) {
            return {};
        }
    }
    const auto image = VehicleArtwork::render(fields[0], fields[1], fields[2], options);
    if (size) {
        *size = image.size();
    }
    if (requestedSize.isValid() && !image.isNull()) {
        return image.scaled(requestedSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    return image;
}
