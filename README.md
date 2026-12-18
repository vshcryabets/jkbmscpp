# jkbmscpp

A C++ library designed for communication and interaction with **Jikong Battery Management Systems (BMS)**.

This library is released under the Apache 2.0 License. 
However, SimpleBLE sample licensed under the GPLv3 license.

Protocol description was taken from the project https://github.com/syssi/esphome-jk-bms/.

## Overview
jkbmscpp provides a streamlined interface to read data and manage Jikong BMS hardware. 
Currently, the library supports communication exclusively over Bluetooth Low Energy (BLE).

## Key Features
**Jikong BMS Integration:** Built specifically to handle Jikong BMS data structures 
and communication protocols.

**Interchangeable BLE Architecture:** The BLE communication layer is completely abstracted 
and pluggable. You are not locked into a single Bluetooth stack.

**SimpleBLE Support:** Out-of-the-box support using SimpleBLE, but it can be easily swapped 
for any other custom BLE implementation depending on your framework or RTOS requirements.

## Compatibility & Testing
The library has been successfully verified and tested using the SimpleBLE implementation 
across the following platforms and architectures:

- macOS (Apple Silicon)

- Linux x86

- Armbian (Specifically tested on Orange Pi Zero 2W/3)

## Build instructions

### Prerequisites

#### Armbian / Linux

Some packages required to build:

```bash
sudo apt install cmake gcc g++ libdbus-cpp-dev
```

#### macOS

CMake and a C++ compiler are required (usually included with Xcode command-line tools).

### Building with CMake (Library + Samples)

The project uses a **single unified root CMake** to build the library and all samples. Follow these steps:

1. **Navigate to the Project Root:**

   ```bash
   cd /path/to/jkbmscpp
   ```

2. **Create a Build Directory:**

   It's recommended to create a separate build directory to keep the source code clean.

   ```bash
   mkdir build
   cd build
   ```

3. **Run CMake:**

   Configure the project using CMake. This will generate the necessary build files for the library and all samples.

   ```bash
   cmake ..
   ```

4. **Build the Project:**

   Compile the library and all samples using `make`. Optionally use parallel jobs for faster builds:

   ```bash
   make                    # Sequential build
   make -j4                # Parallel build with 4 cores (recommended)
   ```

5. **Run the Samples:**

   After building, executables are available in the build directory:

   ```bash
   ./simpleBleSample           # SimpleBLE sample
   ./uiSimpleBleSample         # UI sample with FTXUI
   ```

### Build Configuration Options

The root CMakeLists.txt provides several configuration options via CMake:

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..    # Build type (Debug/Release)
cmake -DUSE_STD_STRING=ON ..           # Use std::string (default: ON)
cmake -DUSE_STATEFLOW=ON ..            # Enable StateFlow support (default: ON)
```

### Running Tests

To run the test suite (if enabled):

```bash
ctest                    # Run all tests
ctest -V                 # Verbose output
```

### Python Convenience Script

Alternatively, you can use the provided Python workflow script for common build tasks:

```bash
python3 workflow_build.py --prepare  # Run cmake configure
python3 workflow_build.py --build    # Build the project
python3 workflow_build.py --test     # Run tests
```
