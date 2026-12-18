#include "CFunctions.h"
#include <string.h>

bool checkFrameStart(const JkBmsDataBuffer buffer) {
    if (buffer.len < 4) {
        return false;
    }
    return buffer.ptr[0] == 0x55 && buffer.ptr[1] == 0xaa && 
           buffer.ptr[2] == 0xeb && buffer.ptr[3] == 0x90;
}

bool checkFrameChecksum(const JkBmsDataBuffer buffer) {
    if (buffer.len < 5) {
        return false;
    }
    uint8_t checksum = 0;
    for (uint16_t i = 0; i < buffer.len - 1; i++) {
        checksum += buffer.ptr[i];
    }
    return checksum == buffer.ptr[buffer.len - 1];
}

uint8_t calculateCRC(const JkBmsDataBuffer buffer) {
    uint8_t crc = 0;
    for (uint16_t i = 0; i < buffer.len; i++) {
        crc += buffer.ptr[i];
    }
    return crc;
}

ControllerError prepareCommandBuffer(uint8_t reg, 
    uint32_t value,
    uint8_t length,
    const JkBmsDataBuffer outBuffer) {
    if (outBuffer.len < 20) {
        return CONTROLLER_ERROR_BUFFER_TOO_SMALL;
    }
    const size_t CRC_FRAME_SIZE = 19;
    uint8_t* frame = outBuffer.ptr;
    memset(frame, 0, outBuffer.len);
    frame[0] = 0xAA;     // start sequence
    frame[1] = 0x55;     // start sequence
    frame[2] = 0x90;     // start sequence
    frame[3] = 0xEB;     // start sequence
    frame[4] = reg;      // holding register
    frame[5] = length;   // size of the value in byte
    frame[6] = value >> 0;
    frame[7] = value >> 8;
    frame[8] = value >> 16;
    frame[9] = value >> 24;
    JkBmsDataBuffer crcBuffer = {frame, CRC_FRAME_SIZE};
    frame[19] = calculateCRC(crcBuffer);
    return CONTROLLER_ERROR_SUCCESS;
}

ControllerError parseCellsInfo(
    const JkBmsDataBuffer buffer,
    uint8_t cellCount,
    CellInfoResponse* out
) {
    if (out == NULL) {
        return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
    }
    if (cellCount == 0) {
        out->error = CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
    }
    if (cellCount > JK_BMS_STRUCTURE_CELLS_COUNT) {
        out->error = CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
    }
    if (!checkFrameStart(buffer)) {
        out->error = CONTROLLER_ERROR_INVALID_MAGIC_BYTES;
        return CONTROLLER_ERROR_INVALID_MAGIC_BYTES;
    }
    if (!checkFrameChecksum(buffer)) {
        out->error = CONTROLLER_ERROR_CRC_MISMATCH;
        return CONTROLLER_ERROR_CRC_MISMATCH;
    }
    if (buffer.len != 300) {
        out->error = CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
    }
    const uint8_t* data = (const uint8_t*)buffer.ptr;
    const uint8_t CELL_INFO_RESPONSE_TYPE = 0x02;
    if (buffer.ptr[4] != CELL_INFO_RESPONSE_TYPE) {
        out->error = CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
        return CONTROLLER_ERROR_INVALID_RESPONSE_TYPE;
    }
    
    out->error = CONTROLLER_ERROR_SUCCESS;
    uint16_t pos = 6;

    // read cell voltages
    for (size_t i = 0; i < cellCount; i++) {
        out->cellVoltages_mV[i] = getUInt16LE(data, pos);
        pos += 2;
    }
    out->enabledCellMask = getUInt32LE(data, pos);
    pos += 4;
    out->averageCellVoltage_mV = getUInt16LE(data, pos);
    pos += 2;
    out->deltaCellVoltage_mV = getUInt16LE(data, pos);
    pos += 2;
    out->maxVoltageCellIndex = data[pos++];
    out->minVoltageCellIndex = data[pos++];

    for (size_t i = 0; i < cellCount; i++) {
        out->cellResistances_mOhm[i] = getUInt16LE(data, pos);
        pos += 2;
    }
    out->powerTubeTemperature = getUInt16LE(data, pos);
    pos += 2;
    out->wireResistanceWarningMask = getUInt32LE(data, pos);
    pos += 4;
    out->batteryVoltage_mV = getUInt32LE(data, pos);
    pos += 4;
    out->batteryPower_mW = getInt32LE(data, pos);
    pos += 4;
    out->chargeCurrent_mA = getInt32LE(data, pos);
    pos += 4;
    out->temperatureSensor1 = getInt16LE(data, pos);
    pos += 2;
    out->temperatureSensor2 = getInt16LE(data, pos);
    pos += 2;        
    out->errorsMask = getUInt16LE(data, pos);
    pos += 2;
    pos += 2; // skip unknown bytes
    out->balanceCurrent_mA = getInt16LE(data, pos);
    pos += 2;
    out->balanceAction = data[pos++];
    out->batteryPercentage = data[pos++];
    out->remainingCapacity_mAh = getUInt32LE(data, pos);
    pos += 4;
    out->fullCapacity_mAh = getUInt32LE(data, pos);
    pos += 4;
    // not yet implemented fields
    out->cycleCount = 0;
    out->totalCycleCapacity_mAh = 0;
    out->sohPercentage = 0;
    out->totalRunTime = 0;
    out->chargingState = 0;
    out->dischargingState = 0;
    out->emergencyTimeCountdown_s = 0;

    return CONTROLLER_ERROR_SUCCESS;
}
