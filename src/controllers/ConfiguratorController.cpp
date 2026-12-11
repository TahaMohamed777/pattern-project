#include "controllers/ConfiguratorController.hpp"
#include "models/ConfigurationJson.hpp"

#include <QFile>
#include <QLocale>
#include <QStringList>

#include <utility>

namespace {
QString fromText(const char* text) {
    return QString::fromUtf8(text);
}

QString formatCents(int cents) {
    const QLocale usd(QLocale::English, QLocale::UnitedStates);
    const int absoluteCents = cents < 0 ? -cents : cents;
    return (cents < 0 ? QStringLiteral("−$") : QStringLiteral("$"))
        + usd.toString(absoluteCents / 100) + QStringLiteral(".")
        + QString::number(absoluteCents % 100).rightJustified(2, QLatin1Char('0'));
}

// Both the cards and the active quote use the same strategy implementations.
std::unique_ptr<PaymentStrategy> makePaymentStrategy(int method) {
    switch (method) {
    case 0: return std::make_unique<CashPayment>();
    case 1: return std::make_unique<InstallmentPayment>();
    case 2: return std::make_unique<BankFinancing>();
    default: return {};
    }
}

QVariantMap formatQuote(const PaymentQuote& quote) {
    return {
        {"vehicle", formatCents(quote.vehicleCents)},
        {"adjustment", (quote.adjustmentCents > 0 ? QStringLiteral("+") : QString())
            + formatCents(quote.adjustmentCents)},
        {"discount", quote.adjustmentCents < 0},
        {"payable", formatCents(quote.payableCents)},
        {"months", quote.months},
        {"monthly", formatCents(quote.monthlyCents)},
    };
}

QVariantMap modelInfo(const ModelEntry& entry) {
    return {
        {"id", fromText(entry.id)},
        {"name", fromText(entry.name)},
        {"basePrice", entry.basePrice},
        {"horsepower", entry.horsepower},
        {"topSpeedMph", entry.topSpeedMph},
        {"description", fromText(entry.description)},
        {"layout", fromText(entry.layout)},
        {"engine", fromText(entry.engine)},
        {"drive", fromText(entry.drive)},
    };
}
}

ConfiguratorController::ConfiguratorController(QObject* parent) : QObject(parent) {
    connect(this, &ConfiguratorController::configurationChanged,
            this, &ConfiguratorController::paymentChanged);
}

QVariantList ConfiguratorController::carModels() const {
    QVariantList list;
    for (const auto& entry : models()) {
        list.append(modelInfo(entry));
    }
    return list;
}

QVariantMap ConfiguratorController::car() const {
    return modelInfo(configuration_ ? configuration_->model() : models().front());
}

bool ConfiguratorController::hasVehicle() const {
    return configuration_.has_value();
}

QVariantMap ConfiguratorController::factoryTrace() const {
    return factoryTrace_;
}

QVariantList ConfiguratorController::options() const {
    QVariantList list;
    for (const auto& entry : features()) {
        const auto& details = entry.details;
        list.append(QVariantMap{
            {"id", fromText(details.id)}, {"name", fromText(details.name)},
            {"category", fromText(details.category)}, {"description", fromText(details.description)},
            {"icon", fromText(details.icon)}, {"cost", details.cost},
            {"selected", configuration_ && configuration_->hasFeature(details.id)},
        });
    }
    return list;
}

QVariantList ConfiguratorController::paintChoices() const {
    QVariantList list;
    for (const auto& paint : paints()) {
        const auto swatch = std::string_view(paint.id) == "factory"
            ? factorySwatch(configuration_ ? configuration_->data().model : models().front().id) : paint.swatch;
        list.append(QVariantMap{{"id", fromText(paint.id)}, {"name", fromText(paint.name)},
                               {"swatch", fromText(swatch)}});
    }
    return list;
}

QVariantList ConfiguratorController::chain() const {
    QVariantList list;
    if (!configuration_) {
        return list;
    }
    for (const auto& entry : configuration_->chain()) {
        list.append(QVariantMap{{"className", QString::fromStdString(entry.className)},
                               {"label", QString::fromStdString(entry.label)},
                               {"addedCost", entry.addedCost}, {"total", entry.total}});
    }
    return list;
}

QString ConfiguratorController::paintId() const {
    return configuration_ ? QString::fromStdString(configuration_->data().paint) : QStringLiteral("factory");
}

QString ConfiguratorController::paintName() const {
    return configuration_ ? fromText(findPaint(configuration_->data().paint)->name) : QString();
}

QString ConfiguratorController::previewOptions() const {
    QStringList ids;
    if (!configuration_) {
        return QStringLiteral("-");
    }
    for (const auto& id : configuration_->data().features) {
        ids.append(QString::fromStdString(id));
    }
    ids.sort();
    return ids.isEmpty() ? QStringLiteral("-") : ids.join(',');
}

QString ConfiguratorController::description() const {
    return configuration_ ? QString::fromStdString(configuration_->vehicle().getDescription()) : QString();
}

int ConfiguratorController::basePrice() const {
    return configuration_ ? configuration_->baseVehicle().getCost() : 0;
}

int ConfiguratorController::optionsPrice() const {
    return totalPrice() - basePrice();
}

int ConfiguratorController::totalPrice() const {
    return configuration_ ? configuration_->vehicle().getCost() : 0;
}

int ConfiguratorController::paymentMethod() const {
    return paymentMethod_;
}

// Quote the full price returned by the outermost decorator.
QVariantMap ConfiguratorController::paymentQuote() const {
    return formatQuote(payment_.calculatePayment(totalPrice()));
}

QVariantList ConfiguratorController::paymentChoices() const {
    const int price = totalPrice();
    QVariantList quotes;
    for (int method = 0; method < 3; ++method) {
        quotes.append(formatQuote(makePaymentStrategy(method)->calculatePayment(price)));
    }
    return quotes;
}

QString ConfiguratorController::paymentStrategyName() const {
    return fromText(payment_.strategyClassName());
}

QString ConfiguratorController::message() const {
    return message_;
}

bool ConfiguratorController::messageIsError() const {
    return messageIsError_;
}

QString ConfiguratorController::formatPrice(int dollars) const {
    return QStringLiteral("$") + QLocale(QLocale::English, QLocale::UnitedStates).toString(dollars);
}

QVariantMap ConfiguratorController::patternCode(int stage) const {
    QString title;
    QStringList paths;
    switch (stage) {
    case 0:
        title = tr("Factory Method");
        paths = {QStringLiteral("src/components/CarFactory.hpp"), QStringLiteral("src/components/Car.hpp")};
        break;
    case 1:
        title = tr("Decorator");
        paths = {QStringLiteral("src/decorators/CarDecorator.cpp"), QStringLiteral("src/decorators/CarDecorator.hpp"),
                 QStringLiteral("src/decorators/Options.hpp")};
        break;
    case 2:
        title = tr("Strategy");
        paths = {QStringLiteral("src/payments/PaymentStrategy.cpp"), QStringLiteral("src/payments/PaymentStrategy.hpp")};
        break;
    default:
        return {};
    }

    QVariantList files;
    for (const auto& path : paths) {
        QFile file(QStringLiteral(":/autoconfig/code/") + path);
        const auto source = file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll())
                                                         : tr("Source file unavailable.");
        files.append(QVariantMap{{"name", path.section('/', -1)}, {"path", path}, {"source", source}});
    }
    return {{"title", title}, {"files", files}};
}

bool ConfiguratorController::buildVehicle(const QString& id) {
    const auto* model = findModel(id.toStdString());
    if (!model) {
        announce(tr("Choose an available vehicle."), true);
        return false;
    }

    // Configuration calls the factory and owns the product it returns.
    configuration_ = Configuration(*model);
    payment_ = PaymentContext{};
    paymentMethod_ = 0;
    recordFactoryCreation();
    emit configurationChanged();
    return true;
}

void ConfiguratorController::recordFactoryCreation() {
    factoryTrace_ = {
        {"vehicle", QString::fromStdString(configuration_->baseVehicle().getDescription())},
        {"factory", fromText(configuration_->model().factory.className())},
        {"method", QStringLiteral("createCar()")},
        {"basePrice", configuration_->baseVehicle().getCost()},
    };
    emit factoryTraceChanged();
}

void ConfiguratorController::selectPaint(const QString& id) {
    if (configuration_ && configuration_->selectPaint(id.toStdString())) {
        emit configurationChanged();
    }
}

void ConfiguratorController::setFeature(const QString& id, bool enabled) {
    if (configuration_ && configuration_->setFeature(id.toStdString(), enabled)) {
        emit configurationChanged();
    }
}

// Change only the payment algorithm. The configured car stays in place.
void ConfiguratorController::selectPayment(int method) {
    if (method == paymentMethod_) {
        return;
    }
    if (auto strategy = makePaymentStrategy(method)) {
        payment_.setStrategy(std::move(strategy));
        paymentMethod_ = method;
        emit paymentChanged();
    }
}

void ConfiguratorController::reset() {
    if (configuration_ && buildVehicle(fromText(configuration_->model().id))) {
        announce(tr("Configuration reset."));
    }
}

void ConfiguratorController::save(const QUrl& file) {
    if (!configuration_) {
        return;
    }
    const auto error = ConfigurationJson::save(file.toLocalFile(), *configuration_);
    announce(error.isEmpty() ? QStringLiteral("Configuration saved.") : error, !error.isEmpty());
}

bool ConfiguratorController::load(const QUrl& file) {
    // Keep the current build when a file is invalid.
    Configuration loaded;
    const auto error = ConfigurationJson::load(file.toLocalFile(), loaded);
    if (error.isEmpty()) {
        configuration_ = std::move(loaded);
        recordFactoryCreation();
        emit configurationChanged();
    }
    announce(error.isEmpty() ? tr("Configuration loaded.") : error, !error.isEmpty());
    return error.isEmpty();
}

void ConfiguratorController::announce(const QString& message, bool error) {
    message_ = message;
    messageIsError_ = error;
    emit messageChanged();
}
