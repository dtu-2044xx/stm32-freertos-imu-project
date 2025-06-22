#include "testCommunication.h"
#include "unity.h"
#include "communication.h"
#include <string.h>

static void testCountOnesInByte() {
    TEST_ASSERT_EQUAL_UINT8(1, countOnesInByte(1));
    TEST_ASSERT_EQUAL_UINT8(5, countOnesInByte(47));
    TEST_ASSERT_EQUAL_UINT8(3, countOnesInByte(22));
    TEST_ASSERT_EQUAL_UINT8(6, countOnesInByte(159));
    TEST_ASSERT_EQUAL_UINT8(7, countOnesInByte(254));
}

static void testInitStateMachine() {
    CommStateMachine_t csm;
    initStateMachine(&csm);
    TEST_ASSERT_EQUAL_UINT8(0, csm.bytesRead);
    TEST_ASSERT_EQUAL_UINT8(0, csm.inPacket);
    TEST_ASSERT_EQUAL_UINT8(0, csm.packetSize);
    TEST_ASSERT_EQUAL_UINT8(0, csm.type);
    TEST_ASSERT_EQUAL(LISTENING, csm.state);
    TEST_ASSERT_EQUAL_size_t(0, csm.destinationTokens);
    TEST_ASSERT_EQUAL_size_t(256 / 8, csm.ownTokens);
    int8_t expectedRxBuf[256] = {0};
    TEST_ASSERT_EQUAL_INT8_ARRAY(expectedRxBuf, csm.rxBuf, 256);
}

static void testPrepareNextPac() {
    CommStateMachine_t csm;
    initStateMachine(&csm);
    csm.bytesRead = 4;
    csm.packetSize = 4;
    csm.inPacket = 1;
    csm.type = LOG_TYPE;
    prepareNextPac(&csm);
    TEST_ASSERT_EQUAL_UINT8(0, csm.bytesRead);
    TEST_ASSERT_EQUAL_UINT8(0, csm.packetSize);
    TEST_ASSERT_EQUAL_UINT8(0, csm.inPacket);
    TEST_ASSERT_EQUAL_UINT8(0, csm.type);
}

static void testUpdateStateMachine() {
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
    TEST_ASSERT_EQUAL_size_t(4, csm.destinationTokens);
    TEST_ASSERT_EQUAL(RUNNING, csm.state);
    
    updateStateMachine(&csm, 0x54);
    TEST_ASSERT_EQUAL(RUNNING, csm.state);
    
    updateStateMachine(&csm, CommHeader);
    TEST_ASSERT_EQUAL(RUNNING, csm.state);
    TEST_ASSERT_EQUAL_UINT8(1, csm.inPacket);
    
    uint8_t status;
    //                 Type  Size  H     E     L     L     O     \0
    char packet1[8] = {0x01, 0x06, 0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x00};
    for (size_t i=0; i<sizeof(packet1); i++) {
        status = updateStateMachine(&csm, packet1[i]);
        if (i < sizeof(packet1)-2) {
            TEST_ASSERT_EQUAL_UINT8(0, status);
        }
    }
    TEST_ASSERT_EQUAL_UINT8(1, status);
    TEST_ASSERT_EQUAL_STRING("Hello", csm.rxBuf);
    TEST_ASSERT_EQUAL_UINT8(0, csm.bytesRead);
    TEST_ASSERT_EQUAL_UINT8(0, csm.inPacket);
    TEST_ASSERT_EQUAL_UINT8(0, csm.packetSize);
    
    memset(csm.rxBuf, 0, sizeof(csm.rxBuf));
    
    uint8_t data2[4] = {0x64, 0x11, 0x14, 0x46};
    uint8_t packet2[7];
    packData(data2, sizeof(data2), packet2, sizeof(packet2), QUATERNIONS_TYPE);
    for (size_t i=0; i<sizeof(packet2); i++) {
        status = updateStateMachine(&csm, packet2[i]);
        if (i == 0) {
            TEST_ASSERT_EQUAL(RUNNING, csm.state);
            TEST_ASSERT_EQUAL_UINT8(1, csm.inPacket);
        }
        if (i < sizeof(packet2)-2) {
            TEST_ASSERT_EQUAL_UINT8(0, status);
        }
    }
    TEST_ASSERT_EQUAL_UINT8(1, status);
    int32_t actual2 =   ((int32_t)(uint8_t)csm.rxBuf[0] << 24) |
                        ((int32_t)(uint8_t)csm.rxBuf[1] << 16) |
                        ((int32_t)(uint8_t)csm.rxBuf[2] <<  8) |
                        ((int32_t)(uint8_t)csm.rxBuf[3] <<  0);
    TEST_ASSERT_EQUAL_INT32(0x64111446, actual2);
}

static void testPackData() {
    uint8_t in1[4] = {0x64, 0x11, 0x14, 0x46};
    uint8_t out1[7];
    TEST_ASSERT_EQUAL_UINT8(0, packData(in1, sizeof(in1), out1, sizeof(out1), QUATERNIONS_TYPE));
    uint8_t expected1[7] = {CommHeader, QUATERNIONS_TYPE, 0x04, 0x64, 0x11, 0x14, 0x46};
    TEST_ASSERT_EQUAL_UINT8_ARRAY(expected1, out1, sizeof(expected1));
}

static void testUnpackLog() {
    uint8_t in1[9] = {CommHeader, LOG_TYPE, 0x06, 0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x00};
    char out[6];
    TEST_ASSERT_EQUAL_UINT8(0, unpackLog(in1, sizeof(in1), out, sizeof(out), 1));
    TEST_ASSERT_EQUAL_STRING("Hello", out);
}

static void testPackLog() {
    char msg1[] = "Hello";
    uint8_t packet1[sizeof(msg1)+HEADERSIZE];
    TEST_ASSERT_EQUAL_UINT8(0, packLog(msg1, sizeof(msg1), packet1, sizeof(packet1)));
    uint8_t expected1[9] = {CommHeader, LOG_TYPE, 0x06, 0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x00};
    TEST_ASSERT_EQUAL_UINT8_ARRAY(expected1, packet1, sizeof(expected1));
}

static void testQuaternionPayload() {
    Message_t msg = {
        .type = QUATERNIONS_TYPE,
        .payload = {
            .quaternions = {0x01234567, 0x12345678, 0x23456789, 0x34567890},
        }
    };
    uint8_t packet[4 * 4 + HEADERSIZE];
    TEST_ASSERT_EQUAL_UINT8(0, packMessage(&msg, packet, sizeof(packet)));
    uint8_t expected[4 * 4 + HEADERSIZE] = {CommHeader, QUATERNIONS_TYPE, 0x10, 0x01, 0x23, 0x45, 0x67, 0x12, 0x34, 0x56, 0x78, 0x23, 0x45, 0x67, 0x89, 0x34, 0x56, 0x78, 0x90};
    TEST_ASSERT_EQUAL_UINT8_ARRAY(expected, packet, sizeof(expected));

    struct mahonyData q;
    TEST_ASSERT_EQUAL_UINT8(0, unpackQuaternion(packet, &q, 1));
    TEST_ASSERT_EQUAL_INT32(msg.payload.quaternions[0], q.q0);
    TEST_ASSERT_EQUAL_INT32(msg.payload.quaternions[1], q.q1);
    TEST_ASSERT_EQUAL_INT32(msg.payload.quaternions[2], q.q2);
    TEST_ASSERT_EQUAL_INT32(msg.payload.quaternions[3], q.q3);
}

void runTestCommunication() {
    RUN_TEST(testCountOnesInByte);
    RUN_TEST(testInitStateMachine);
    RUN_TEST(testPrepareNextPac);
    RUN_TEST(testUpdateStateMachine);
    RUN_TEST(testPackData);
    RUN_TEST(testPackLog);
    RUN_TEST(testUnpackLog);
    RUN_TEST(testQuaternionPayload);
}