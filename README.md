# AutoConfig

AutoConfig is a Windows desktop car configurator built with C++17 and Qt Quick. Choose a Chevrolet Corvette, Ford Mustang or BMW M4, select a paint finish, and combine eight options. Compare cash, installment and bank financing quotes in **Order Summary**. Save your configuration to JSON and inspect the live C++ Decorator chain.

## Run on Windows

If your copy includes the prebuilt `build-local\AutoConfig-Code.exe`, launch it directly. The source build produces `AutoConfig.exe`.

### Prerequisites

- Windows with a **Qt 6.5 or newer desktop kit**. The project was tested with **Qt 6.8.3 and MinGW 13.1 64-bit**.
- A C++17 compiler that matches the Qt kit, **CMake 3.21 or newer**, and **Ninja**. With the [Qt Online Installer](https://doc.qt.io/qt-6.8/get-and-install-qt.html), select the desktop **MinGW 64-bit** build, its matching MinGW compiler, CMake and Ninja. Select Qt Creator if you want to build from the IDE.
- A copy of this repository. On GitHub, choose **Code → Download ZIP** and extract it, or clone the repository with Git. Keep the `assets`, `src`, and `ui` folders in the project root.

### Option 1 · Qt Creator

1. In Qt Creator, open the root **CMakeLists.txt**.
2. Select the **Desktop Qt MinGW 64-bit** kit that matches your Qt installation and choose **Configure Project**.
3. Choose **Run**, or press **Ctrl+R**, to build and launch AutoConfig.

### Option 2 · PowerShell

Open PowerShell in the extracted repository root, where `CMakeLists.txt` is located. Adjust the Qt folder and version to match your installation. For the Qt 6.8.3 MinGW kit installed under `C:\Qt`, use these commands.

```powershell
$qtRoot = 'C:\Qt'
$qtKit = "$qtRoot\6.8.3\mingw_64"
$compiler = "$qtRoot\Tools\mingw1310_64\bin"
$env:Path = "$qtKit\bin;$compiler;$qtRoot\Tools\CMake_64\bin;$qtRoot\Tools\Ninja;$env:Path"

cmake -S . -B build -G Ninja "-DCMAKE_PREFIX_PATH=$qtKit" "-DCMAKE_CXX_COMPILER=$compiler\g++.exe" -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
.\build\AutoConfig.exe
```

AutoConfig opens a desktop window and runs offline. Vehicle photos, materials, and diagrams are included in the app at build time. Launch the executable from the same PowerShell session so Windows can locate the matching Qt libraries.

### If the build stalls

| Message or symptom | What to check |
| --- | --- |
| CMake cannot find `Qt6` | Set `$qtKit` to the desktop kit folder containing `lib\cmake\Qt6`. |
| Ninja or `g++` is missing | Install those components, or fix their paths in the PowerShell setup. |
| The compiler or Qt kit changed | Use a fresh build directory, such as `-B build-new`, for the new kit. |
| Windows reports a missing Qt DLL | Run from Qt Creator or keep that kit's `bin` directory on `PATH` when launching. |

With a C++17 toolchain and no Qt, you can check the pricing and configuration model using `cmake -S . -B build-core -DAUTOCONFIG_BUILD_UI=OFF`, followed by `cmake --build build-core` and `ctest --test-dir build-core --output-on-failure`.

## Presentation demo

1. Open **Vehicle Showroom** and browse all three models. Turn on **Developer Mode**, select the **Corvette** at **$70,000**, and click **Build Your Car**. The trace shows the factory that created the car. In **Customize**, try a paint and move among the four synchronized views.
2. Add **GPS Navigation** in **Technology** and **Leather Seats** in **Interior**. The vehicle total is **$73,000**.
3. Open **Design Pattern Inspector** to see the nested objects. Select **Next step** to follow each `getCost()` call into the base car and each price returning back out. Open **UML class diagram** to connect the objects to their classes.
4. Select **Continue to Checkout** and compare **Cash Payment ($69,350)**, **Installment Payment ($80,300)** and **Bank Financing ($83,950)**. The monthly estimates and adjustment update immediately.
5. Use **01. Select Vehicle** to browse the Mustang, then **02. Customize** to resume your Corvette. To start a fresh build, select **Build Your Car** and confirm the replacement. You can also confirm the itemized quote, save the configuration, and load the JSON to restore the saved model, paint and options. Reset restores the active model's defaults and cash payment.

The preview composites changes onto four retouched studio images per model rendered at double the source resolution. Exterior views show the selected paint, forged sports wheels, glass roof, woven carbon trim, and performance brake calipers. The interior shows coordinated paint accents, textured leather upholstery, navigation, a perforated metal speaker grille, and ambient lighting. If an option cannot be seen from the current camera, adding it opens a view where it is visible. Prices, option availability and preview artwork are illustrative.

The showroom uses manufacturer-rated specs for representative versions of each model. AutoConfig prices and payment terms are for the classroom demonstration. [Chevrolet Corvette Stingray](https://www.chevrolet.com/performance/previous-year/corvette/stingray) · [Ford Mustang GT](https://media.ford.com/content/dam/fordmedia/North%20America/US/product/2020/mustang/2020-Mustang-Tech_Specs.pdf) · [BMW M4 Coupe](https://www.press.bmwgroup.com/usa/article/detail/T0317577EN_US/the-new-2021-bmw-m3-sedan-and-m4-coupe)

## Architecture and coursework

- [Project report, four UML class diagrams, and demonstration script](docs/PROJECT-REPORT.md)
- [Decorator UML class diagram](docs/decorator.svg)
- [Vehicle image provenance and preview scope](assets/cars/ASSETS.md)

The `src/components` folder contains the car products and Factory Method creators. The `src/decorators` and `src/payments` folders contain the Decorator and Strategy classes. The `src/models` folder owns the catalog, active configuration and JSON persistence. `src/controllers` connects the C++ state to `ui`, which contains the QML controls and rendering. `tests` exercises the domain and JSON flow. CTest also checks that the QML application starts.

See [Qt's CMake guide](https://doc.qt.io/qt-6/cmake-build-qml-application.html) for background on the build configuration.
"# pattern-project" 
