cmake_minimum_required(VERSION 3.21)
project(AutoConfig VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
include(CTest)
option(AUTOCONFIG_BUILD_UI "Build the Qt desktop application and JSON tests" ON)

add_library(autoconfig_core
    src/decorators/CarDecorator.cpp
    src/models/Catalog.cpp
    src/models/Configuration.cpp
    src/payments/PaymentStrategy.cpp
)
target_include_directories(autoconfig_core PUBLIC src)

if(BUILD_TESTING)
    add_executable(autoconfig_tests tests/CoreTests.cpp)
    target_link_libraries(autoconfig_tests PRIVATE autoconfig_core)
    add_test(NAME decorator_and_configuration COMMAND autoconfig_tests)
endif()

if(AUTOCONFIG_BUILD_UI)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Quick QuickControls2)
    qt_standard_project_setup(REQUIRES 6.5)

    add_library(autoconfig_json src/models/ConfigurationJson.cpp)
    target_link_libraries(autoconfig_json PUBLIC autoconfig_core Qt6::Core)

    qt_add_executable(AutoConfig
        src/main.cpp
        src/controllers/ConfiguratorController.cpp
        src/controllers/ConfiguratorController.hpp
        src/controllers/CarImageProvider.cpp
        src/controllers/StudioPhoto.cpp
        src/controllers/VehicleArtwork.cpp
    )
    target_link_libraries(AutoConfig PRIVATE autoconfig_json Qt6::Quick Qt6::QuickControls2)
    set_target_properties(AutoConfig PROPERTIES WIN32_EXECUTABLE TRUE)

    set(ui_files
        ui/Main.qml
        ui/VehicleShowroom.qml
        ui/CustomizationStudio.qml
        ui/CheckoutPage.qml
        ui/PaymentIcon.qml
        ui/FactoryTrace.qml
        ui/PatternCodeViewer.qml
        ui/PatternDiagramViewer.qml
        ui/ActionButton.qml
        ui/Gallery.qml
        ui/FeaturePanel.qml
        ui/PriceSummary.qml
        ui/PaymentSection.qml
        ui/PatternInspector.qml
        ui/DecoratorChain.qml
        ui/Theme.qml
    )
    foreach(file IN LISTS ui_files)
        get_filename_component(filename "${file}" NAME)
        set_source_files_properties("${file}" PROPERTIES QT_RESOURCE_ALIAS "${filename}")
    endforeach()
    set_source_files_properties(ui/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
    qt_add_qml_module(AutoConfig URI AutoConfigUi RESOURCE_PREFIX /qt/qml QML_FILES ${ui_files})

    file(GLOB car_assets CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "assets/cars/*.jpg")
    file(GLOB finish_assets CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "assets/cars/finishes/*.png")
    file(GLOB icon_assets CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "assets/icons/*.svg")
    qt_add_resources(AutoConfig artwork PREFIX /autoconfig
        FILES ${car_assets} ${finish_assets} ${icon_assets} assets/cars/preview-regions.json
            docs/decorator.svg docs/factory-method.svg docs/strategy.svg)

    # Show the same C++ files the compiler uses, including in the standalone build.
    qt_add_resources(pattern_source assets/pattern-source.qrc)
    target_sources(AutoConfig PRIVATE ${pattern_source})

    if(BUILD_TESTING)
        add_executable(autoconfig_json_tests tests/JsonTests.cpp)
        target_link_libraries(autoconfig_json_tests PRIVATE autoconfig_json)
        add_test(NAME save_and_load_json COMMAND autoconfig_json_tests)
        add_test(NAME qml_startup COMMAND AutoConfig --smoke-test)
        set_tests_properties(qml_startup PROPERTIES ENVIRONMENT
            "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software;QT_FORCE_STDERR_LOGGING=1")
    endif()
endif()
