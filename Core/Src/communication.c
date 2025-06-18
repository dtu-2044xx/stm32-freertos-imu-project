#include "communication.h"
#include <stdio.h>

uint16_t convertByteToSWDataChar(uint8_t byte)
{
    uint16_t dataChar = 0;

    uint8_t oneBitCount = countOnesInByte(byte);

    if (oneBitCount % 2 == 0)
    {
        dataChar = ((uint16_t)PARITY_ONE << 8) | byte;
    }
    else
    {
        dataChar = ((uint16_t)PARITY_ZERO << 8) | byte;
    }
    return dataChar;
}

uint8_t checkParity(uint16_t dataChar)
{
    uint8_t upper = dataChar & 0x00FF;
    uint8_t lower = dataChar >> 8;
    uint8_t parityError = (countOnesInByte(upper) + countOnesInByte(lower)) % 2 == 0;
    return !parityError;
}

uint8_t countOnesInByte(uint8_t byte)
{
    uint8_t count = 0;
    uint8_t mask = 0x01;
    for (uint8_t i = 0; i < 8; i++)
    {
        if (byte & mask)
            count++;
        mask = mask << 1;
    }
    return count;
}

void initStateMachine(CommStateMachine_t *csm) {
    csm->bytesRead = 0;
    csm->inPacket = 0;
    csm->packetSize = 0;
    csm->state = LISTENING;
    csm->tokens = 0;
    for (uint8_t i=0; i<255; i++) {
        csm->rxBuf[i] = 0;
    }
}

void updateStateMachine(CommStateMachine_t *csm, int8_t byte) {
    switch (byte)
    {
    case CommNULL:
        if (csm->state == LISTENING) {
            csm->state = CONNECTING;
        }
        break;
    
    case CommFCT:
        if (csm->state == CONNECTING) {
            csm->tokens += 1;
            if (csm->tokens >= 4) {
                csm->state = RUNNING;
            }
        }
        break;

    case CommHeader:
        if (csm->state == RUNNING) {
            csm->inPacket = 1;
        }
        break;

    default:
        if (csm->inPacket == 1) {
            if (csm->packetSize == 0) {
                // If we're inside a packet and the size is zero, then we're reading the size
                csm->packetSize = (uint8_t) byte;
                csm->bytesRead = 0;
            } else {
                // If we're inside a packet and we have a size, then we're reading data
                csm->rxBuf[csm->bytesRead] = byte;
                csm->bytesRead++;
                if (csm->bytesRead == csm->packetSize) {
                    // We're done reading
                    csm->bytesRead = 0;
                    csm->packetSize = 0;
                    csm->inPacket = 0;
                }
            }
        }
        break;
    }
}