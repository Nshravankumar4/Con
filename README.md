# Automotive SFC HMI Simulator

A learning project that models the flow:

`SFC Init/Update/Set/Get -> C++ signal/slot -> HMI controller -> QML properties -> simulated display`

It is **not** the Hyundai Mobis proprietary ALTON/SFC SDK and does not connect to vehicle hardware.

## Ubuntu prerequisites

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build git qt6-base-dev qt6-declarative-dev qt6-tools-dev qt6-tools-dev-tools qml6-module-qtquick qml6-module-qtquick-controls dlt-daemon libdlt-dev
```

## Build

```bash
cmake -S . -B build -G Ninja
cmake --build build -j"$(nproc)"
```

## Run

```bash
./build/Automotive_SFC_HMI_Simulator
```

See the project source and CMakeLists for the simulator implementation. It demonstrates SFC Init/Update/Set/Get, Qt signal/slot delivery, HMI property updates, QML display updates, optional native DLT logging, and a simulated downstream output failure. Supported signals: SPEED, FUEL, ENGINE_TEMP, WARNING, UID.
