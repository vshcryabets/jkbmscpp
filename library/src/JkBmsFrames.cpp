#include "JkBmsFrames.h"
#include <string.h>

namespace JkBmsCpp {

    Expected<DeviceInfoResponse, ControllerError> parseDeviceInfo(
        const JkBmsDataBuffer buffer) {
        if (!checkFrameStart(buffer)) {
            return CONTROLLER_ERROR_INVALID_MAGIC_BYTES;
        }
        if (!checkFrameChecksum(buffer)) {
            return CONTROLLER_ERROR_CRC_MISMATCH;
        }
        if (buffer.len != 300) {
            return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        }
        const char* data = (const char*)buffer.ptr;
        if (data[4] != static_cast<char>(ResponseType::DEVICE_INFO)) {
            return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        }
        DeviceInfoResponse response;
        // Parsing logic to extract fields from buffer
        response.vendorId = JkBmsString(data + 6, strnlen(data + 6, 16));
        response.hwVersion = JkBmsString(data + 22, strnlen(data + 22, 8));
        response.swVersion = JkBmsString(data + 30, strnlen(data + 30, 8));
        response.uptimeSeconds = getUInt32LE(buffer.ptr, 38);
        response.powerOnCounter = getUInt32LE(buffer.ptr, 42);
        response.deviceName = JkBmsString(data + 46, strnlen(data + 46, 16));
        response.devicePasscode = JkBmsString(data + 62, strnlen(data + 62, 16));
        response.manufacturedate = JkBmsString(data + 78, strnlen(data + 78, 8));
        response.serialNumber = JkBmsString(data + 86, strnlen(data + 86, 11));
        response.passcode = JkBmsString(data + 97, strnlen(data + 97, 5));
        response.userData = JkBmsString(data + 102, strnlen(data + 102, 16));
        response.setupPasscode = JkBmsString(data + 118, strnlen(data + 118, 16));
        return response;
    }

    Expected<ResponseType, ControllerError> getResponseType(
        const JkBmsDataBuffer buffer
    ) {
        if (!checkFrameStart(buffer)) {
            return CONTROLLER_ERROR_INVALID_MAGIC_BYTES;
        }
        if (buffer.len < 5) {
            return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        }
        const uint8_t* data = buffer.ptr;
        ResponseType responseType = static_cast<ResponseType>(data[4]);
        switch (responseType) {
            case ResponseType::SETTINGS:
            case ResponseType::CELL_INFO:
            case ResponseType::DEVICE_INFO:
                return responseType;
            default:
                return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        }
    }

};