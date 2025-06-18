#ifndef _COMMUNICATION_H_
#define _COMMUNICATION_H_

#include <stdint.h>

// Special characters, all with correct parity bit
#define CommNULL    0x7F
#define CommFCT     0x7E
#define CommHeader  0x7D

// Parity byte for data characters
#define PARITY_ONE  0xFE
#define PARITY_ZERO 0xFC

// Function prototypes
uint16_t convertByteToSWDataChar(uint8_t byte);
uint8_t checkParity(uint16_t dataChar);
uint8_t countOnesInByte(uint8_t byte);

typedef enum {
    LISTENING,
    CONNECTING,
    RUNNING,
} CommState;

typedef struct CommStateMachine {
    CommState state;
    size_t tokens;
    uint8_t inPacket;
    uint8_t packetSize;
    uint8_t bytesRead;
    int8_t rxBuf[256];
} CommStateMachine_t;

void initStateMachine(CommStateMachine_t *csm);
void updateStateMachine(CommStateMachine_t *csm, int8_t byte);

#endif /* _COMMUNICATION_H_ */
