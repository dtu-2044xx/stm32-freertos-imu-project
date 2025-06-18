#include "unity.h"
#include "communication.h"
#include <string.h>

void testCountOnesInByte() {
    TEST_ASSERT_EQUAL_UINT8(1, countOnesInByte(1));
    TEST_ASSERT_EQUAL_UINT8(5, countOnesInByte(47));
    TEST_ASSERT_EQUAL_UINT8(3, countOnesInByte(22));
    TEST_ASSERT_EQUAL_UINT8(6, countOnesInByte(159));
    TEST_ASSERT_EQUAL_UINT8(7, countOnesInByte(254));
}

void testCheckParity() {
    TEST_ASSERT_TRUE_MESSAGE(checkParity(0x02FF),   "Test case 1 failed");
    TEST_ASSERT_TRUE_MESSAGE(checkParity(0x00BF),   "Test case 2 failed");
    TEST_ASSERT_FALSE_MESSAGE(checkParity(0x02B3),  "Test case 3 failed");
}

void testConvertByteToSWDataChar() {
    TEST_ASSERT_EQUAL_UINT16(0xFE66, convertByteToSWDataChar(0x66));
    TEST_ASSERT_EQUAL_UINT16(0xFCBC, convertByteToSWDataChar(0xBC));
    TEST_ASSERT_EQUAL_UINT16(0xFCC7, convertByteToSWDataChar(0xC7));
    TEST_ASSERT_EQUAL_UINT16(0xFE99, convertByteToSWDataChar(0x99));
}

void testInitStateMachine() {
    CommStateMachine_t csm;
    initStateMachine(&csm);
    TEST_ASSERT_EQUAL_UINT8(0, csm.bytesRead);
    TEST_ASSERT_EQUAL_UINT8(0, csm.inPacket);
    TEST_ASSERT_EQUAL_UINT8(0, csm.packetSize);
    TEST_ASSERT_EQUAL(LISTENING, csm.state);
    TEST_ASSERT_EQUAL_size_t(0, csm.tokens);
    int8_t expectedRxBuf[256] = {0};
    TEST_ASSERT_EQUAL_INT8_ARRAY(expectedRxBuf, csm.rxBuf, 256);
}

void testUpdateStateMachine() {
    CommStateMachine_t csm;
    initStateMachine(&csm);
    
    updateStateMachine(&csm, 0x00);
    TEST_ASSERT_EQUAL(LISTENING, csm.state);
    
    updateStateMachine(&csm, CommNULL);
    TEST_ASSERT_EQUAL(CONNECTING, csm.state);
    
    updateStateMachine(&csm, 0x42);
    TEST_ASSERT_EQUAL(CONNECTING, csm.state);
    
    updateStateMachine(&csm, CommFCT);
    TEST_ASSERT_EQUAL(CONNECTING, csm.state);
    updateStateMachine(&csm, CommFCT);
    TEST_ASSERT_EQUAL(CONNECTING, csm.state);
    updateStateMachine(&csm, CommFCT);
    TEST_ASSERT_EQUAL(CONNECTING, csm.state);
    updateStateMachine(&csm, CommFCT);
    TEST_ASSERT_EQUAL_size_t(4, csm.tokens);
    TEST_ASSERT_EQUAL(RUNNING, csm.state);
    
    updateStateMachine(&csm, 0x54);
    TEST_ASSERT_EQUAL(RUNNING, csm.state);
    
    updateStateMachine(&csm, CommHeader);
    TEST_ASSERT_EQUAL(RUNNING, csm.state);
    TEST_ASSERT_EQUAL_UINT8(1, csm.inPacket);
    
    char packet1[7] = {0x06, 0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x00};
    for (size_t i=0; i<sizeof(packet1); i++) {
        updateStateMachine(&csm, packet1[i]);
    }
    TEST_ASSERT_EQUAL_STRING("Hello", csm.rxBuf);
    TEST_ASSERT_EQUAL_UINT8(0, csm.bytesRead);
    TEST_ASSERT_EQUAL_UINT8(0, csm.inPacket);
    TEST_ASSERT_EQUAL_UINT8(0, csm.packetSize);

    memset(csm.rxBuf, 0, sizeof(csm.rxBuf));

    int8_t packet2[6] = {0x7D, 0x04, 0x64, 0x11, 0x14, 0x46};
    for (size_t i=0; i<sizeof(packet2); i++) {
        updateStateMachine(&csm, packet2[i]);
        if (i == 0) {
            TEST_ASSERT_EQUAL(RUNNING, csm.state);
            TEST_ASSERT_EQUAL_UINT8(1, csm.inPacket);
        }
    }
    int32_t actual2 =   ((int32_t)(uint8_t)csm.rxBuf[0] << 24) |
                        ((int32_t)(uint8_t)csm.rxBuf[1] << 16) |
                        ((int32_t)(uint8_t)csm.rxBuf[2] <<  8) |
                        ((int32_t)(uint8_t)csm.rxBuf[3] <<  0);
    TEST_ASSERT_EQUAL_INT32(0x64111446, actual2);
}