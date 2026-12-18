#include <simpleble/SimpleBLE.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdarg>

#include "JkBmsSourceSimpleBleImpl.h"
#include "JkBmsController.h"

class ConsoleLog : public JkBmsCpp::Log {
public:
    virtual void info(const char* format, ...) override {
        va_list args;
        va_start(args, format);
        std::cout << "[INFO] ";
        vprintf(format, args);
        std::cout << std::endl;
        va_end(args);
    }
    
    virtual void error(const char* format, ...) override {
        va_list args;
        va_start(args, format);
        std::cerr << "[ERROR] ";
        vprintf(format, args);
        std::cerr << std::endl;
        va_end(args);
    }
};

int main() {
    ConsoleLog consoleLog;
    consoleLog.info("SimpleBLE Test Starting...");
    
    try {
        // Check if any adapters are available
        auto adapters = SimpleBLE::Adapter::get_adapters();
        
        if (adapters.empty()) {
            consoleLog.info("No Bluetooth adapters found!");
            return 1;
        }
        
        consoleLog.info("Found %lu Bluetooth adapter(s):", adapters.size());
        
        for (size_t i = 0; i < adapters.size(); i++) {
            consoleLog.info("%lu). %s - %s", i, adapters[i].identifier().c_str(), 
                            adapters[i].address().c_str());
        }
        
        // Use the first available adapter
        auto adapter = adapters[0];
        
        consoleLog.info("Using adapter: %s", adapter.identifier().c_str());
        
        // Start scanning for 5 seconds
        consoleLog.info("Starting BLE scan for 5 seconds...");
        
        adapter.scan_start();
        std::this_thread::sleep_for(std::chrono::seconds(10));
        adapter.scan_stop();
        
        // Get scan results
        auto peripherals = adapter.scan_get_results();
        
        consoleLog.info("Found %lu BLE device(s):", peripherals.size());

        consoleLog.info("\t0). Exit");
        int autoJkBms = 0;
        for (size_t i = 0; i < peripherals.size(); i++) {
            auto& peripheral = peripherals[i];
            std::string name = peripheral.identifier().empty() ? "Unknown" : peripheral.identifier();
            consoleLog.info("\t%lu). %s (%s)", i + 1, name.c_str(), peripheral.address().c_str());
            if (name.find("JK_BD") != std::string::npos) {
                autoJkBms = static_cast<int>(i + 1);
            }
        }

        consoleLog.info("Select a device to connect to (0 to exit): ");
        size_t choice = autoJkBms;
        std::cin >> choice;
        if (choice < 1) {
            consoleLog.info("Exiting...");
            return 0;
        }
        if (choice > peripherals.size()) {
            consoleLog.info("Invalid choice!");
            return 1;
        }
        auto& selected_peripheral = peripherals[choice - 1];
        consoleLog.info("Connecting to %s...", selected_peripheral.identifier().c_str());

        JkBmsSourceSimpleBleImpl source(selected_peripheral, consoleLog);
        JkBmsCpp::Controller controller(consoleLog);
        
        controller.start(&source);

        do {
            consoleLog.info("Connected! Staying connected for 15 seconds...");
            auto deviceInfo = controller.readDeviceState().get();

            if (!deviceInfo.has_value()) {
                consoleLog.error("Error parsing device info: %u", 
                                static_cast<uint8_t>(deviceInfo.error()));
                break;
            } else {
                consoleLog.info("Device Info:");
                consoleLog.info("  Vendor ID: %s", deviceInfo.value().vendorId.c_str());
                consoleLog.info("  HW Version: %s", deviceInfo.value().hwVersion.c_str());
                consoleLog.info("  SW Version: %s", deviceInfo.value().swVersion.c_str());
                consoleLog.info("  Uptime (s): %u", deviceInfo.value().uptimeSeconds);
                consoleLog.info("  Power On Counter: %u", deviceInfo.value().powerOnCounter);
                consoleLog.info("  Device Name: %s", deviceInfo.value().deviceName.c_str());
                consoleLog.info("  Serial Number: %s", deviceInfo.value().serialNumber.c_str());
            }

            for (int i = 0; i < 10; i++) {
                auto timeout = std::chrono::seconds(5);  // Increased timeout
                std::this_thread::sleep_for(std::chrono::seconds(3));  // Increased delay
                
                consoleLog.info("Read cells %d", (i + 1));
                auto fut = controller.readCellsState();
                std::future_status status = fut.wait_for(timeout);

                if (status ==  std::future_status::ready) {
                    // Result is ready, safe to call get()
                    auto cellsInfo = fut.get();

                    if (cellsInfo.error != CONTROLLER_ERROR_SUCCESS) {
                        consoleLog.info("Error reading cell info: %d", (int)cellsInfo.error);
                    } else {
                        consoleLog.info("Cells Info:");
                        for (size_t cell = 0; cell < JK_BMS_STRUCTURE_CELLS_COUNT; cell++) {
                            if (cellsInfo.cellVoltages_mV[cell] == 0) {
                                break;
                            }
                            consoleLog.info("  Cell %lu: %u mV", (cell + 1), 
                                           cellsInfo.cellVoltages_mV[cell]);
                        }
                        consoleLog.info("  Battery Voltage: %u mV", cellsInfo.batteryVoltage_mV);
                        consoleLog.info("  Battery Power: %u mW", cellsInfo.batteryPower_mW);
                        consoleLog.info("  Charge Current: %d mA", cellsInfo.chargeCurrent_mA);
                        consoleLog.info("  Temperature Sensor 1: %.1f °C", 
                                       cellsInfo.temperatureSensor1/10.0f);
                        consoleLog.info("  Temperature Sensor 2: %.1f °C", 
                                       cellsInfo.temperatureSensor2/10.0f);
                        consoleLog.info("  Balance Current: %u mA action = %d", 
                                       cellsInfo.balanceCurrent_mA, 
                                       (int)cellsInfo.balanceAction);
                        consoleLog.info("  State of Charge: %u %%", cellsInfo.batteryPercentage);
                    }
                    break;
                } else if (status == std::future_status::timeout) {
                    consoleLog.info("Timeout occurred! The task is still running.");
                } else if (status == std::future_status::deferred) {
                    consoleLog.info("Task is deferred (not started yet). call get() to run it synchronously.");
                } else {
                    consoleLog.info("Unknown future status.");
                }
            }            
        } while(false);
        
        std::this_thread::sleep_for(std::chrono::seconds(30));

        controller.end();
    } catch (const std::exception& e) {
        consoleLog.error("Error: %s", e.what());
        return 1;
    }
    return 0;
}