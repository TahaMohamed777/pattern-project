# AutoConfig project report

## Problem Description

A buyer needs to compare car models, combine options, and see how a payment method changes the final quote. The configurator needs to create the selected model, price any combination of options, and change payment methods while keeping the customized car available.

## Application Overview

AutoConfig is a C++17 and Qt 6 desktop application for Windows. It offers a Chevrolet Corvette, Ford Mustang, and BMW M4, with nine paint choices, four synchronized photo views per model, and eight options. The Design Pattern Inspector shows the live Decorator chain. Order Summary compares three payment methods and shows the final payable amount and monthly estimate. Configuration files save the model, paint, and ordered options. Prices and payment terms are illustrative.

## Selected Design Patterns

| Pattern | Type | Responsibility |
| --- | --- | --- |
| Factory Method | Creational | Create the base car selected by the user. |
| Decorator | Structural | Add independently priced options by wrapping the car. |
| Strategy | Behavioral | Apply a payment calculation to the customized vehicle price. |

## Design Problem

- **Factory Method.** The configuration needs to assemble every selected model through the same workflow. Each creator owns the decision about which concrete product it constructs. The catalog maps model IDs to factories and `Configuration` calls the virtual `createCar()` method.
- **Decorator.** A subclass for every options combination would multiply the number of classes across models. Each wrapper adds one cost and description while preserving the `Car` interface. The same feature class can wrap any model or decorated car.
- **Strategy.** Payment methods have different calculations and terms. Each method implements one calculation behind `PaymentStrategy`. The controller can change the active strategy without discarding the selected car, paint, or features.

## Pattern Components and Roles

| Pattern participant | C++ class | Responsibility |
| --- | --- | --- |
| Abstract product and component | `Car` | Defines `getDescription()` and `getCost()`. |
| Concrete products and components | `Corvette`, `Mustang`, `BMWM4` | Supply base names and prices of $70,000, $45,000, and $80,000 respectively. |
| Abstract creator | `CarFactory` | Defines the virtual `createCar()` factory method. |
| Concrete creators | `CorvetteFactory`, `MustangFactory`, `BMWFactory` | Construct a Corvette, Mustang, or BMW M4 respectively and return it through the `Car` interface. |
| Abstract decorator | `CarDecorator` | Owns the wrapped `Car`, delegates to it, and extends its description and price. |
| Concrete decorators | `GPSDecorator`, `SunroofDecorator`, `LeatherSeatsDecorator`, `PremiumAudioDecorator` | Supply GPS navigation, a glass roof, leather upholstery, and premium audio details and fees, respectively. |
| Concrete decorators | `SportsWheelsDecorator`, `CarbonFiberDecorator`, `AmbientLightingDecorator`, `PerformanceDecorator` | Supply sports wheels, carbon-fiber trim, ambient lighting, and a performance package, respectively. |
| Strategy interface | `PaymentStrategy` | Defines `calculatePayment(vehicleDollars)`. |
| Concrete strategies | `CashPayment`, `InstallmentPayment`, `BankFinancing` | Apply a 5% discount, a 10% fee over 24 months, or a 15% fee over 36 months, respectively. |
| Strategy context | `PaymentContext` | Owns the active strategy, replaces it through `setStrategy()`, and delegates quote calculation. |
| Strategy result | `PaymentQuote` | Carries the original price, signed adjustment, final amount, term, and monthly estimate. Money is stored as integer cents. |
| Configuration client | `Configuration` | Validates IDs, obtains the product from a factory, and rebuilds the decorator chain when needed. |
| Catalog entry | `ModelEntry` | Associates a model ID and gallery specifications with a `CarFactory`. |
| Presentation adapter | `ConfiguratorController` | Connects QML selections to the configuration and payment context, and supplies formatted quotes to the UI. |

## UML Class Diagrams

### Factory Method

[Open the illustrated Factory Method class diagram](factory-method.svg).

```mermaid
classDiagram
    direction LR
    class CarFactory {
        <<abstract>>
        +createCar() CarPtr
        +className() string
    }
    class Car {
        <<abstract>>
        +getDescription() string
        +getCost() int
    }
    CarFactory <|-- CorvetteFactory
    CarFactory <|-- MustangFactory
    CarFactory <|-- BMWFactory
    Car <|-- Corvette
    Car <|-- Mustang
    Car <|-- BMWM4
    ModelEntry --> CarFactory : selects creator
    Configuration ..> ModelEntry : reads catalog
    CorvetteFactory ..> Corvette : creates
    MustangFactory ..> Mustang : creates
    BMWFactory ..> BMWM4 : creates
```

### Decorator

```mermaid
classDiagram
    class Car {
        <<abstract>>
        +getDescription() string
        +getCost() int
    }
    class CarDecorator {
        <<abstract>>
        +getDescription() string
        +getCost() int
        +wrappedCar() Car
        +details() FeatureDetails
    }
    Car <|-- Corvette
    Car <|-- Mustang
    Car <|-- BMWM4
    Car <|-- CarDecorator
    CarDecorator *-- "1" Car : wraps
    CarDecorator <|-- GPSDecorator
    CarDecorator <|-- SunroofDecorator
    CarDecorator <|-- LeatherSeatsDecorator
    CarDecorator <|-- PremiumAudioDecorator
    CarDecorator <|-- SportsWheelsDecorator
    CarDecorator <|-- CarbonFiberDecorator
    CarDecorator <|-- AmbientLightingDecorator
    CarDecorator <|-- PerformanceDecorator
```

[Open the Decorator diagram used in the app.](decorator.svg)

### Strategy

[Open the illustrated Strategy class diagram](strategy.svg).

```mermaid
classDiagram
    direction LR
    class PaymentContext {
        +setStrategy(strategy)
        +calculatePayment(vehicleDollars) PaymentQuote
    }
    class PaymentStrategy {
        <<abstract>>
        +calculatePayment(vehicleDollars) PaymentQuote
    }
    class PaymentQuote {
        +vehicleCents int
        +adjustmentCents int
        +payableCents int
        +months int
        +monthlyCents int
    }
    PaymentContext *-- "1" PaymentStrategy : delegates to
    PaymentStrategy <|-- CashPayment
    PaymentStrategy <|-- InstallmentPayment
    PaymentStrategy <|-- BankFinancing
    PaymentStrategy ..> PaymentQuote : returns
```

### Integrated class diagram

The diagram shows the Corvette with GPS and leather seats as an example. The catalogs can select any of the three factories and any of the eight decorators.

```mermaid
classDiagram
    ConfiguratorController *-- Configuration : owns vehicle choices
    ConfiguratorController *-- PaymentContext : owns payment choice
    Configuration ..> ModelEntry : looks up car model
    ModelEntry --> CarFactory : references
    CarFactory <|-- CorvetteFactory
    CorvetteFactory ..> Corvette : creates
    Configuration *-- "1" Car : owns configured car
    Car <|-- Corvette
    Car <|-- CarDecorator
    CarDecorator *-- "1" Car : wraps
    CarDecorator <|-- GPSDecorator
    CarDecorator <|-- LeatherSeatsDecorator
    ConfiguratorController ..> Car : reads getCost
    PaymentContext *-- "1" PaymentStrategy : delegates
    PaymentStrategy <|-- CashPayment
    PaymentStrategy <|-- InstallmentPayment
    PaymentStrategy <|-- BankFinancing
    PaymentStrategy ..> PaymentQuote : returns
```

## Implementation

The complete source and report are in the [AutoConfig GitHub repository](https://github.com/TahaMohamed777/autoconfig-decorator). Follow the [README](../README.md) to build with Qt Creator or PowerShell and run CTest.

- [Factory Method code](../src/components/CarFactory.hpp)
- [Decorator code](../src/decorators)
- [Strategy code](../src/payments)
- [Configuration and catalog](../src/models)
- [Controller and QML integration](../src/controllers/ConfiguratorController.cpp)

## Component Interaction

1. The showroom reads vehicle names, specifications, and prices from the catalog. When the user selects **Build Your Car**, the controller passes the catalog entry to `Configuration`. That entry supplies the concrete factory and `createCar()` constructs the base product. Developer Mode displays the actual factory and returned model, the current decorator classes, and the active C++ payment strategy.
2. `Configuration` adds wrappers to the same factory-created car. Removing an option reconnects its inner car to the rest of the chain. The outermost `Car` returns its total by delegating inward and adding each fee as calls return.
3. The controller passes that total to `PaymentContext`. The active strategy returns the payment adjustment, final payable amount, and monthly estimate. The three checkout cards use the same strategy classes to show a preview for each method. QML displays the returned values alongside the selected paint and itemized options.
4. Selecting a different payment method replaces the strategy only. Changing the car or features also refreshes the quote with the selected payment method. Loading a vehicle from JSON preserves the current payment selection. Switching stages preserves the active build. Reset restores the current model's default configuration and cash payment.

## Benefits of Using the Patterns

- **Low coupling.** Vehicle assembly uses `CarFactory` and `Car`. The payment context accepts any `PaymentStrategy` and receives a price independent of the model and options. QML delegates calculations to C++.
- **High cohesion.** Creators build base products, decorators price individual features, and strategies calculate one payment method each.
- **Extensibility.** A new model can supply a product, factory, and catalog entry. A new option adds a decorator and catalog entry. A new payment method adds a strategy and a selectable control.

## Demonstration

1. In the showroom, enable **Developer Mode**, choose **Chevrolet Corvette** ($70,000), and click **Build Your Car**. Look for `CorvetteFactory::createCar()`. Then select **GPS Navigation** (+$1,200) and **Leather Seats** (+$1,800).
2. Open **Design Pattern Inspector** and step through the wrappers. The configured vehicle costs **$73,000**.
3. Select **Continue to Checkout** and switch between the three methods. The paint, options, gallery, and Decorator chain keep the selected configuration.

| Payment method | Adjustment | Final payable | Monthly estimate |
| --- | ---: | ---: | ---: |
| Cash Payment | −$3,650.00 | $69,350.00 | Paid in full |
| Installment Payment | +$7,300.00 | $80,300.00 | $3,345.83 for 24 months |
| Bank Financing | +$10,950.00 | $83,950.00 | $2,331.94 for 36 months |

Monthly estimates are rounded to the nearest cent. The final payable amount is calculated before dividing by the term.

## Conclusion

AutoConfig combines creational, structural, and behavioral patterns in one workflow. Factory Method creates the selected base model, Decorator adds features and calculates the vehicle price, and Strategy turns that price into a payment quote. The tests cover the three concrete factory products, decorator pricing, payment calculations, JSON save and load, live previews, and payment changes in the QML order summary.
