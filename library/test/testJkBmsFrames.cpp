#include <catch2/catch_test_macros.hpp>
#include <iostream>

#include "JkBmsFrames.h"
#include "CppWrappers.h"
#include "JkBmsTools.h"

using namespace JkBmsCpp;

constexpr uint8_t SAMPLE_DEVICE_INFO_FRAME[] = {
0x55, 0xaa, 0xeb, 0x90, 
0x03, 
0x4b, 
0x4a, 0x4b, 0x5f, 0x42, 0x44, 0x36, 0x41, 0x32, 0x30, 0x53, 0x31, 0x30, 0x50, 0x00, 0x00, 0x00, 
0x31, 0x31, 0x2e, 0x58, 0x57, 0x00, 0x00, 0x00, 
0x31, 0x31, 0x2e, 0x32, 0x38, 0x31, 0x00, 0x00, 
0xa8, 0x6b, 0x09, 0x01, // uptimeSeconds
0x35, 0x00, 0x00, 0x00, // powerOnCounter
0x4a, 0x4b,
0x5f, 0x42, 0x44, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x30, 0x50, 0x00, 0x00, 0x00, 0x31, 0x31,
0x31, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x34,
0x30, 0x36, 0x30, 0x38, 0x00, 0x00, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x31,
0x00, 0x30, 0x30, 0x30, 0x30, 0x00, 0x49, 0x6e, 0x70, 0x75, 0x74, 0x20, 0x55, 0x73, 0x65, 0x72,
0x64, 0x61, 0x74, 0x61, 0x00, 0x00, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x66,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x49, 0x6e, 0x70, 0x75, 0x74, 0x20, 0x55, 0x73, 0x65, 0x72,
0x64, 0x61, 0x74, 0x61, 0x00, 0x00,
0xfc, 0xf9, 0xff, 0xff, 0x1f, 0x2d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0f, 0x00, 0x00,
0x00, 0x00, 0xc0, 0xd8, 0x03, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x6c
};
    

TEST_CASE("checkFrameStart", "[JkBmsFrames]") {
    uint8_t correctBuffer[] = {0x55, 0xaa, 0xeb, 0x90, 0x00};
    ::JkBmsDataBuffer buffer1 = {correctBuffer, 5};    
    REQUIRE(::checkFrameStart(buffer1) == true);

    uint8_t incorrectBuffer[] = {0x22, 0xaa, 0xeb, 0x90, 0x00};
    ::JkBmsDataBuffer buffer2 = {incorrectBuffer, 5};
    REQUIRE(::checkFrameStart(buffer2) == false);

    ::JkBmsDataBuffer buffer3 = {(uint8_t*)SAMPLE_DEVICE_INFO_FRAME, 
        sizeof(SAMPLE_DEVICE_INFO_FRAME)};    
    REQUIRE(::checkFrameStart(buffer3) == true);
}

TEST_CASE("checkFrameChecksum", "[JkBmsFrames]") {
    uint8_t correctBuffer[] = {0x55, 0xaa, 0xeb, 0x90, 0x01, 0x7b};
    ::JkBmsDataBuffer buffer1 = {correctBuffer, 6};    
    REQUIRE(::checkFrameChecksum(buffer1) == true);

    uint8_t incorrectBuffer[] = {0x55, 0xaa, 0xeb, 0x90, 0x01, 0x2f};
    ::JkBmsDataBuffer buffer2 = {incorrectBuffer, 6};    
    REQUIRE(::checkFrameChecksum(buffer2) == false);

    ::JkBmsDataBuffer buffer3 = {(uint8_t*)SAMPLE_DEVICE_INFO_FRAME, 
        sizeof(SAMPLE_DEVICE_INFO_FRAME)};    
    REQUIRE(::checkFrameChecksum(buffer3) == true);
}

TEST_CASE("parseDeviceInfo", "[JkBmsFrames]") {
    ::JkBmsDataBuffer buffer = {(uint8_t*)SAMPLE_DEVICE_INFO_FRAME, 
        sizeof(SAMPLE_DEVICE_INFO_FRAME)};
    auto deviceInfo = JkBmsCpp::parseDeviceInfo(buffer);
    REQUIRE(deviceInfo.has_value() == true);
    auto info = deviceInfo.value();
    REQUIRE(info.vendorId == "JK_BD6A20S10P");
    REQUIRE(info.hwVersion == "11.XW");
    REQUIRE(info.swVersion == "11.281");
    REQUIRE(info.uptimeSeconds == 0x1096ba8);
    REQUIRE(info.powerOnCounter == 53);
    REQUIRE(info.deviceName == "JK_BD1234560P");
    REQUIRE(info.devicePasscode == "1111");
    REQUIRE(info.manufacturedate == "240608");
    REQUIRE(info.serialNumber == "1234567891");
}

TEST_CASE("calculateCRC", "[JkBmsFrames]") {
    uint8_t byteBuffer[20];
    ::JkBmsDataBuffer buffer = {byteBuffer, (uint16_t)sizeof(byteBuffer)};
    prepareCommandBuffer(0x96, 0, 0, buffer);
    ::JkBmsDataBuffer crcBuffer = {buffer.ptr, (uint16_t)(buffer.len - 1)};
    uint8_t crc = ::calculateCRC(crcBuffer);
    REQUIRE(crc == 0x10);
}

TEST_CASE("prepareCommandBuffer", "[JkBmsFrames]") {
    uint8_t byteBuffer[20];
    ::JkBmsDataBuffer buffer = {byteBuffer, (uint16_t)sizeof(byteBuffer)};
    prepareCommandBuffer(0x38, 0x12345678, 4, buffer);
    REQUIRE(byteBuffer[0] == 0xaa);
    REQUIRE(byteBuffer[1] == 0x55);
    REQUIRE(byteBuffer[2] == 0x90);
    REQUIRE(byteBuffer[3] == 0xeb);
    REQUIRE(byteBuffer[4] == 0x38);
    REQUIRE(byteBuffer[5] == 0x04);
    REQUIRE(byteBuffer[6] == 0x78);
    REQUIRE(byteBuffer[7] == 0x56);
    REQUIRE(byteBuffer[8] == 0x34);
    REQUIRE(byteBuffer[9] == 0x12);
    REQUIRE(byteBuffer[10] == 0x00);
    REQUIRE(byteBuffer[11] == 0x00);
    REQUIRE(byteBuffer[12] == 0x00);
    REQUIRE(byteBuffer[13] == 0x00);
    REQUIRE(byteBuffer[14] == 0x00);
    REQUIRE(byteBuffer[15] == 0x00);
    REQUIRE(byteBuffer[16] == 0x00);
    REQUIRE(byteBuffer[17] == 0x00);
    REQUIRE(byteBuffer[18] == 0x00);
    REQUIRE(byteBuffer[19] == 0xca); // checksum
}

TEST_CASE("getResponseType tests", "[JkBmsFrames]") {
    
    SECTION("Valid CELL_INFO response type") {
        std::vector<uint8_t> buffer = {0x55, 0xaa, 0xeb, 0x90, 0x02}; // CELL_INFO = 0x02
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE(result.has_value());
        REQUIRE(result.value() == ResponseType::CELL_INFO);
    }
    
    SECTION("Valid DEVICE_INFO response type") {
        std::vector<uint8_t> buffer = {0x55, 0xaa, 0xeb, 0x90, 0x03}; // DEVICE_INFO = 0x03
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE(result.has_value());
        REQUIRE(result.value() == ResponseType::DEVICE_INFO);
    }
    
    SECTION("Valid SETTINGS response type") {
        std::vector<uint8_t> buffer = {0x55, 0xaa, 0xeb, 0x90, 0x01}; // SETTINGS = 0x01
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE(result.has_value());
        REQUIRE(result.value() == ResponseType::SETTINGS);
    }
    
    SECTION("Invalid magic bytes") {
        std::vector<uint8_t> buffer = {0x54, 0xaa, 0xeb, 0x90, 0x02}; // Wrong first byte
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE_FALSE(result.has_value());
        REQUIRE(result.error() == CONTROLLER_ERROR_INVALID_MAGIC_BYTES);
    }
    
    SECTION("Buffer too small") {
        std::vector<uint8_t> buffer = {0x55, 0xaa, 0xeb}; // Only 3 bytes
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE_FALSE(result.has_value());
        REQUIRE(result.error() == CONTROLLER_ERROR_INVALID_MAGIC_BYTES);
    }
    
    SECTION("Buffer exactly 4 bytes - missing response type") {
        std::vector<uint8_t> buffer = {0x55, 0xaa, 0xeb, 0x90}; // Missing response type byte
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE_FALSE(result.has_value());
        REQUIRE(result.error() == CONTROLLER_ERROR_INVALID_RESPONSE_TYPE);
    }
    
    SECTION("Invalid response type") {
        std::vector<uint8_t> buffer = {0x55, 0xaa, 0xeb, 0x90, 0xFF}; // Invalid response type
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE_FALSE(result.has_value());
        REQUIRE(result.error() == CONTROLLER_ERROR_INVALID_RESPONSE_TYPE);
    }
    
    SECTION("Another invalid response type") {
        std::vector<uint8_t> buffer = {0x55, 0xaa, 0xeb, 0x90, 0x00}; // Invalid response type
        ::JkBmsDataBuffer dataBuffer = {(uint8_t*)buffer.data(), (uint16_t)buffer.size()};
        
        auto result = getResponseType(dataBuffer);
        REQUIRE_FALSE(result.has_value());
        REQUIRE(result.error() == CONTROLLER_ERROR_INVALID_RESPONSE_TYPE);
    }
}