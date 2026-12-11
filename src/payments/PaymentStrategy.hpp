#pragma once

#include <memory>

// A quote keeps currency values in cents and uses zero months for cash.
struct PaymentQuote {
    int vehicleCents;
    int adjustmentCents;
    int payableCents;
    int months;
    int monthlyCents;
};

// Common interface for the available pricing algorithms.
class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    virtual PaymentQuote calculatePayment(int vehicleDollars) const = 0;
    virtual const char* className() const = 0;
};

// Applies a 5% discount to the configured vehicle.
class CashPayment final : public PaymentStrategy {
public:
    PaymentQuote calculatePayment(int vehicleDollars) const override;
    const char* className() const override { return "CashPayment"; }
};

// Adds 10% and spreads the payable amount over 24 months.
class InstallmentPayment final : public PaymentStrategy {
public:
    PaymentQuote calculatePayment(int vehicleDollars) const override;
    const char* className() const override { return "InstallmentPayment"; }
};

// Adds 15% and spreads the payable amount over 36 months.
class BankFinancing final : public PaymentStrategy {
public:
    PaymentQuote calculatePayment(int vehicleDollars) const override;
    const char* className() const override { return "BankFinancing"; }
};

// Owns the current strategy and delegates each quote to it.
class PaymentContext {
public:
    void setStrategy(std::unique_ptr<PaymentStrategy> strategy);
    PaymentQuote calculatePayment(int vehicleDollars) const;
    const char* strategyClassName() const { return strategy_->className(); }

private:
    std::unique_ptr<PaymentStrategy> strategy_ = std::make_unique<CashPayment>();
};
