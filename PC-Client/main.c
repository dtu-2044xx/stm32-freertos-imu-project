#include "serial.h"
#include <stdio.h>
#include "communication.h"
#include "timer.h"

int main() {
    const char* port = "\\\\.\\COM7";
    uint32_t baudRate = 115200;

    SerialHandle_t handle = serialOpen(port, baudRate);
    if (!handle) {
        printf("Could not open port\n");
        return 1;
    }

    CommStateMachine_t csm;
    initStateMachine(&csm);
    uint8_t byte;
    uint8_t nul[1] = {CommNULL};
    uint8_t fct[1] = {CommFCT};

    while (1) {
        serialWrite(handle, nul, sizeof(nul));
        if (csm.ownTokens > 0) {
            serialWrite(handle, fct, sizeof(fct));
            csm.ownTokens--;
        }
        int bytesRead = serialRead(handle, &byte, 1, 2000);
        if (bytesRead > 0) {
            if (updateStateMachine(&csm, byte) == 1) {
                struct mahonyData q;
                unpackQuaternion(csm.rxBuf, &q, 0);
                printf("\r\n%d %d %d %d\r\n",q.q0, q.q1, q.q2, q.q3);
                csm.ownTokens += 2;
            }
        } else {
            printf("Not received anything\n");
        }
    }
}