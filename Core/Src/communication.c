#include "communication.h"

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
    csm->destinationTokens = 0;
    csm->ownTokens = 256 / 8;
    for (size_t i=0; i<256; i++) {
        csm->rxBuf[i] = 0;
    }
    csm->type = UNKNOWN_TYPE;
}

void prepareNextPac(CommStateMachine_t *csm) {
    csm->bytesRead = 0;
    csm->packetSize = 0;
    csm->inPacket = 0;
    csm->type = UNKNOWN_TYPE;
}

uint8_t updateStateMachine(CommStateMachine_t *csm, uint8_t byte) {
    switch (byte)
    {
    case CommNULL:
        if (csm->state == LISTENING) {
            csm->state = CONNECTING;
        }
        break;
    
    case CommFCT:
        if (csm->destinationTokens < 32) {
            csm->destinationTokens += 1;
        }
        if (csm->state == CONNECTING && csm->destinationTokens >= 4) {
            csm->state = RUNNING;
        }
        break;

    case CMDStart:
        if (csm->inPacket == 0) {
            return 2;
        }
    
    case CMDStop:
    if (csm->inPacket == 0) {
        return 3;
    }

    case CommHeader:
        if (csm->state == RUNNING) {
            csm->inPacket = 1;
        }
        break;

    default:
        if (csm->inPacket == 1) { // We've read the Header
            if (csm->type == UNKNOWN_TYPE) { 
                csm->type = (PacketType) byte;
            } else { // We've read the type
                if (csm->packetSize == 0) {
                    // If we're inside a packet and the size is zero, then we're reading the size
                    csm->packetSize = (uint8_t) byte;
                    csm->bytesRead = 0;
                } else {
                    // If we're inside a packet and we have a size, then we're reading data
                    csm->rxBuf[csm->bytesRead] = (int8_t) byte;
                    csm->bytesRead++;
                    if (csm->bytesRead == csm->packetSize) {
                        // We're done reading
                        prepareNextPac(csm);
                        return 1;
                    }
                }
            }
        }
        break;
    }
    return 0;
}

uint8_t packData(uint8_t *in, size_t inLen, uint8_t *out, size_t outLen, PacketType type) {
    // Error if out is too small
    if (outLen < inLen + HEADERSIZE) {
        return 1;
    }

    out[HEADERIDX] = CommHeader;
    out[TYPEIDX] = type;
    out[DATALENIDX] = inLen;

    for (size_t i=0; i<inLen; i++) {
        out[i + HEADERSIZE] = in[i];
    }

    return 0;
}

uint8_t unpackLog(uint8_t *in, size_t inLen, char* out, size_t outLen, uint8_t withHeader) {
    uint8_t offset = 0;
    if (withHeader == 1) {
        offset = HEADERSIZE;
    }

    // Error if out is too small
    if (outLen < (inLen - offset)) {
        return 1;
    }

    size_t dataLen = in[DATALENIDX];
    for (size_t i=0; i<dataLen; i++) {
        out[i] = (char) in[i + offset];
    }

    return 0;
}

uint8_t packLog(char* in, size_t inLen, uint8_t *out, size_t outLen) {
    return packData((uint8_t*) in, inLen, out, outLen, LOG_TYPE);
}

uint8_t packQuaternion(int32_t w, int32_t x, int32_t y, int32_t z, uint8_t *out, size_t outLen) {
    uint8_t in[16];
    in[0]  = (uint8_t) ((w >> 24) & 0x00FF);
    in[1]  = (uint8_t) ((w >> 16) & 0x00FF);
    in[2]  = (uint8_t) ((w >>  8) & 0x00FF);
    in[3]  = (uint8_t) ((w >>  0) & 0x00FF);
    in[4]  = (uint8_t) ((x >> 24) & 0x00FF);
    in[5]  = (uint8_t) ((x >> 16) & 0x00FF);
    in[6]  = (uint8_t) ((x >>  8) & 0x00FF);
    in[7]  = (uint8_t) ((x >>  0) & 0x00FF);
    in[8]  = (uint8_t) ((y >> 24) & 0x00FF);
    in[9]  = (uint8_t) ((y >> 16) & 0x00FF);
    in[10] = (uint8_t) ((y >>  8) & 0x00FF);
    in[11] = (uint8_t) ((y >>  0) & 0x00FF);
    in[12] = (uint8_t) ((z >> 24) & 0x00FF);
    in[13] = (uint8_t) ((z >> 16) & 0x00FF);
    in[14] = (uint8_t) ((z >>  8) & 0x00FF);
    in[15] = (uint8_t) ((z >>  0) & 0x00FF);
    return packData(in, sizeof(in), out, outLen, QUATERNIONS_TYPE);
}

uint8_t unpackQuaternion(uint8_t *in, struct mahonyData *out, uint8_t withHeader) {
    uint8_t offset = 0;
    if (withHeader == 1) {
        offset = HEADERSIZE;
    }

   out->w =    ((int32_t)(uint8_t)in[offset + 0]  << 24) |
                ((int32_t)(uint8_t)in[offset + 1]  << 16) |
                ((int32_t)(uint8_t)in[offset + 2]  <<  8) |
                ((int32_t)(uint8_t)in[offset + 3]  <<  0);
    out->x =   ((int32_t)(uint8_t)in[offset + 4]  << 24) |
                ((int32_t)(uint8_t)in[offset + 5]  << 16) |
                ((int32_t)(uint8_t)in[offset + 6]  <<  8) |
                ((int32_t)(uint8_t)in[offset + 7]  <<  0);
    out->y =   ((int32_t)(uint8_t)in[offset + 8]  << 24) |
                ((int32_t)(uint8_t)in[offset + 9]  << 16) |
                ((int32_t)(uint8_t)in[offset + 10] <<  8) |
                ((int32_t)(uint8_t)in[offset + 11] <<  0);
    out->z =   ((int32_t)(uint8_t)in[offset + 12] << 24) |
                ((int32_t)(uint8_t)in[offset + 13] << 16) |
                ((int32_t)(uint8_t)in[offset + 14] <<  8) |
                ((int32_t)(uint8_t)in[offset + 15] <<  0);

    return 0;
}

uint8_t packMessage(const Message_t* msg, uint8_t *out, size_t outLen) {
    switch (msg->type)
    {
    case QUATERNIONS_TYPE:
        return packQuaternion(msg->payload.quaternions[0], msg->payload.quaternions[1], msg->payload.quaternions[2], msg->payload.quaternions[3], out, outLen);
    
    default:
        return 1;
    }
}