#include "decorators/Options.hpp"
#include "models/Configuration.hpp"
#include "payments/PaymentStrategy.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void baseCarPricing() {
    const auto corvette = CorvetteFactory().createCar();
    const auto mustang = MustangFactory().createCar();
    const auto bmw = BMWFactory().createCar();
    require(dynamic_cast<const Corvette*>(corvette.get()) && corvette->getCost() == 70'000, "Corvette product");
    require(dynamic_cast<const Mustang*>(mustang.get()) && mustang->getCost() == 45'000, "Mustang product");
    require(dynamic_cast<const BMWM4*>(bmw.get()) && bmw->getCost() == 80'000, "BMW M4 product");
}

void singleAndMultipleDecorators() {
    CarPtr car = std::make_unique<Corvette>();
    car = std::make_unique<GPSDecorator>(std::move(car));
    require(car->getCost() == 71'200, "Single option price");
    car = std::make_unique<LeatherSeatsDecorator>(std::move(car));
    car = std::make_unique<PremiumAudioDecorator>(std::move(car));
    require(car->getCost() == 74'500, "Stacked price");
    require(car->getDescription() == "Chevrolet Corvette + GPS Navigation + Leather Seats + Premium Audio System",
            "Stacked description");
}

void removalAndInspection() {
    Configuration config(*findModel("corvette"));
    const auto* factoryProduct = &config.vehicle();
    config.setFeature("gps", true);
    config.setFeature("leather", true);
    config.setFeature("audio", true);
    const auto chain = config.chain();
    require(chain.size() == 4 && chain[0].className == "Corvette", "Base appears first");
    require(chain[1].className == "GPSDecorator" && chain[1].total == 71'200, "First wrapping step");
    require(chain[3].className == "PremiumAudioDecorator" && chain[3].total == 74'500, "Outer wrapping step");
    require(config.setFeature("gps", false), "Remove a feature from inside the chain");
    require(config.vehicle().getCost() == 73'300, "Price after removal");
    require(config.chain()[1].className == "LeatherSeatsDecorator", "Remaining selection order");
    require(&config.baseVehicle() == factoryProduct, "Adding and removing options keeps the same factory product");
    require(config.setFeature("audio", false) && config.setFeature("leather", false)
            && &config.vehicle() == factoryProduct, "Removing the outer wrappers restores the original object");
}

void modelPaintAndReset() {
    Configuration config;
    require(config.setFeature("performance", true), "Select a performance feature");
    require(config.selectPaint("amber"), "Switch paint");
    require(config.selectModel("mustang"), "Switch to Mustang");
    require(config.vehicle().getCost() == 50'000 && config.data().paint == "amber",
            "Model change retains paint and options");
    require(config.selectModel("m4") && config.vehicle().getCost() == 85'000, "Switch to BMW M4");
    config.reset();
    require(config.data().model == "corvette" && config.data().paint == "factory" &&
            config.data().features.empty() && config.vehicle().getCost() == 70'000, "Reset all choices");
}

void duplicatesAndInvalidData() {
    Configuration config;
    config.setFeature("gps", true);
    config.setFeature("gps", true);
    require(config.data().features.size() == 1 && config.vehicle().getCost() == 71'200,
            "Duplicate selection remains idempotent");
    require(!config.replace({"mustang", "ice", {"gps", "gps"}}), "Reject duplicate saved options");
    require(!config.selectModel("unknown") && !config.selectPaint("unknown") &&
            !config.setFeature("unknown", true), "Reject unknown IDs");
    require(config.data().model == "corvette" && config.vehicle().getCost() == 71'200,
            "Invalid changes preserve last valid state");
}

void paymentSwitching() {
    Configuration config;
    config.setFeature("gps", true);
    config.setFeature("leather", true);
    const auto* customized = &config.vehicle();
    PaymentContext payment;
    const auto cash = payment.calculatePayment(customized->getCost());
    require(cash.vehicleCents == 7'300'000 && cash.adjustmentCents == -365'000 &&
            cash.payableCents == 6'935'000 && cash.months == 0 && cash.monthlyCents == 0,
            "Cash discount on the customized total");

    payment.setStrategy(std::make_unique<InstallmentPayment>());
    const auto installments = payment.calculatePayment(customized->getCost());
    require(installments.adjustmentCents == 730'000 && installments.payableCents == 8'030'000 &&
            installments.months == 24 && installments.monthlyCents == 334'583, "24-month installment quote");

    payment.setStrategy(std::make_unique<BankFinancing>());
    const auto bank = payment.calculatePayment(customized->getCost());
    require(bank.adjustmentCents == 1'095'000 && bank.payableCents == 8'395'000 &&
            bank.months == 36 && bank.monthlyCents == 233'194, "36-month financing quote");
    require(&config.vehicle() == customized && config.chain().size() == 3, "Payment preserves the decorated car");

    config.selectModel("mustang");
    require(config.baseVehicle().getCost() == 45'000 && config.vehicle().getCost() == 48'000 &&
            payment.calculatePayment(config.vehicle().getCost()).payableCents == 5'520'000,
            "Changing model requotes with the active strategy and retained options");
}

void allOptions() {
    Configuration config;
    for (const auto& option : features()) {
        require(config.setFeature(option.details.id, true), "Enable every decorator");
    }
    require(config.chain().size() == 9 && config.vehicle().getCost() == 88'300, "All eight options");
}
}

int main() {
    try {
        baseCarPricing();
        singleAndMultipleDecorators();
        removalAndInspection();
        modelPaintAndReset();
        duplicatesAndInvalidData();
        allOptions();
        paymentSwitching();
        std::cout << "Passed seven core test groups.\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
