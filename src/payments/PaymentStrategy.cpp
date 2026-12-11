#include "payments/PaymentStrategy.hpp"

#include <utility>

PaymentQuote CashPayment::calculatePayment(int vehicleDollars) const {
    const int vehicleCents = vehicleDollars * 100;
    const int discountCents = vehicleDollars * 5;
    return {vehicleCents, -discountCents, vehicleCents - discountCents, 0, 0};
}

PaymentQuote InstallmentPayment::calculatePayment(int vehicleDollars) const {
    const int vehicleCents = vehicleDollars * 100;
    const int feeCents = vehicleDollars * 10;
    const int payableCents = vehicleCents + feeCents;
    const int months = 24;
    // Adding half the divisor rounds the estimate to the nearest cent.
    return {vehicleCents, feeCents, payableCents, months, (payableCents + months / 2) / months};
}

PaymentQuote BankFinancing::calculatePayment(int vehicleDollars) const {
    const int vehicleCents = vehicleDollars * 100;
    const int feeCents = vehicleDollars * 15;
    const int payableCents = vehicleCents + feeCents;
    const int months = 36;
    return {vehicleCents, feeCents, payableCents, months, (payableCents + months / 2) / months};
}

void PaymentContext::setStrategy(std::unique_ptr<PaymentStrategy> strategy) {
    if (strategy) {
        strategy_ = std::move(strategy);
    }
}

PaymentQuote PaymentContext::calculatePayment(int vehicleDollars) const {
    return strategy_->calculatePayment(vehicleDollars);
}
