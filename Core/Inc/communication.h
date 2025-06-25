#ifndef _COMMUNICATION_H_
#define _COMMUNICATION_H_

#include <stdint.h>
#include <stddef.h>
#include "sensorFusion.h"

// Special characters
#define CommNULL    0x7F
#define CommFCT     0x7E
#define CommHeader  0x7D

#define CMDStart   0x7C
#define CMDStop    0x7B

// Packet format
#define HEADERSIZE  3
#define HEADERIDX   0
#define TYPEIDX     1
#define DATALENIDX  2

// Enums
typedef enum {
    LISTENING,
    CONNECTING,
    RUNNING,
    STATE_COUNT,
} CommState;

typedef enum {
    UNKNOWN_TYPE,
    LOG_TYPE,
    DEBUG_TYPE,
    QUATERNIONS_TYPE,
    MONITORCMD_TYPE,
    PACKET_COUNT,
} PacketType;

// Structs
typedef struct CommStateMachine {
    CommState state;
    size_t destinationTokens;
    size_t ownTokens;
    uint8_t inPacket;
    PacketType type;
    uint8_t packetSize;
    uint8_t bytesRead;
    int8_t rxBuf[256];
} CommStateMachine_t;

typedef struct {
    char logMsg[128];
} LogPayload_t;

typedef struct {
    PacketType type;
    union {
        int32_t quaternions[4];
    } payload;
} Message_t;

// Function prototypes
uint8_t countOnesInByte(uint8_t byte);
void initStateMachine(CommStateMachine_t *csm);
uint8_t updateStateMachine(CommStateMachine_t *csm, uint8_t byte);
uint8_t packData(uint8_t *in, size_t inLen, uint8_t *out, size_t outLen, PacketType type);
uint8_t unpackLog(uint8_t *in, size_t inLen, char* out, size_t outLen, uint8_t withHeader);
void prepareNextPac(CommStateMachine_t *csm);
uint8_t packLog(char* in, size_t inLen, uint8_t *out, size_t outLen);
uint8_t packMessage(const Message_t* msg, uint8_t *out, size_t outLen);
uint8_t unpackQuaternion(uint8_t *in, struct mahonyData *out, uint8_t withHeader);

#endif /* _COMMUNICATION_H_ */
