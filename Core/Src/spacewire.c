#include "spacewire.h"

uint16_t convertByteToSWDataChar(uint8_t byte) {
    uint16_t dataChar = 0;

    uint8_t oneBitCount = countOnesInByte(byte);

    if (oneBitCount % 2 == 0) {
        dataChar = ((uint16_t)PARITY_ONE << 8) | byte;
    } else {
        dataChar = ((uint16_t)PARITY_ZERO << 8) | byte;
    }
    return dataChar;
}

uint8_t checkParity(uint16_t dataChar) {
    uint8_t upper = dataChar & 0x00FF;
    uint8_t lower = dataChar >> 8;
    uint8_t parityError = (countOnesInByte(upper) + countOnesInByte(lower)) % 2 == 0;
    return !parityError;
}

uint8_t countOnesInByte(uint8_t byte) {
    uint8_t count = 0;
    uint8_t mask = 0x01;
    for (uint8_t i=0; i<8; i++) {
        if (byte & mask)
            count++;
        mask = mask << 1;
    }
    return count;
}