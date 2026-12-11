#pragma once

#include <QQuickImageProvider>

class CarImageProvider final : public QQuickImageProvider {
public:
    CarImageProvider();
    QImage requestImage(const QString& id, QSize* size, const QSize& requestedSize) override;
};
