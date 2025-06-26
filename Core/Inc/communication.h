#ifndef _COMMUNICATION_H_
#define _COMMUNICATION_H_

#include <stdint.h>
#include <stddef.h>

// Special characters
#define CommNULL    0x7F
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
    CONNECTING,
    RUNNING,
} CommState;

typedef enum {
    UNKNOWN_TYPE,
    QUATERNIONS_TYPE,
} PacketType;

// Structs
typedef struct CommStateMachine {
    CommState state;
    uint8_t inPacket;
    PacketType type;
    uint8_t packetSize;
    uint8_t bytesRead;
    int8_t rxBuf[256];
} CommStateMachine_t;

typedef struct {
    PacketType type;
    union {
        int32_t quaternions[4];
    } payload;
} Message_t;

// Function prototypes
void initStateMachine(CommStateMachine_t *csm);
uint8_t updateStateMachine(CommStateMachine_t *csm, uint8_t byte);
void prepareNextPac(CommStateMachine_t *csm);
uint8_t packMessage(const Message_t* msg, uint8_t *out, size_t outLen);
uint8_t packData(uint8_t *in, size_t inLen, uint8_t *out, size_t outLen, PacketType type);
uint8_t unpackQuaternion(uint8_t *in, int32_t *out, size_t outLen, uint8_t withHeader);

#endif /* _COMMUNICATION_H_ */
