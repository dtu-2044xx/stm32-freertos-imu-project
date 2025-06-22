#include "serial.h"
#include <stdio.h>
#include "communication.h"
#include "timer.h"
#include "windows.h"

typedef struct {
  CommStateMachine_t csm;
  HANDLE mutex;
} CSM_MTX_t;

SerialHandle_t handle;

DWORD WINAPI rxThread(LPVOID lpParam) {
    CSM_MTX_t* csmMTX = (CSM_MTX_t*) lpParam;
    uint8_t byte;
    for (;;) {
        int bytesRead = serialRead(handle, &byte, 1, 2000);
        if (bytesRead > 0) {
            //printf("%c",byte);
            WaitForSingleObject(csmMTX->mutex, INFINITE);
            if (updateStateMachine(&csmMTX->csm, byte) == 1) {
                struct mahonyData q;
                unpackQuaternion(csmMTX->csm.rxBuf, &q, 0);
                printf("\r\n%d %d %d %d\r\n", q.q0, q.q1, q.q2, q.q3);
                csmMTX->csm.ownTokens = 32 - csmMTX->csm.ownTokens;
            }
            ReleaseMutex(csmMTX->mutex);
        }
        else {
            printf("Not received anything\n");
        }
    }
}

DWORD WINAPI txThread(LPVOID lpParam) {
    CSM_MTX_t* csmMTX = (CSM_MTX_t*) lpParam;
    uint8_t nul[1] = {CommNULL};
    uint8_t fct[1] = {CommFCT};
    for (;;) {
        serialWrite(handle, nul, sizeof(nul));
        WaitForSingleObject(csmMTX->mutex, INFINITE);
        if (csmMTX->csm.ownTokens > 0) {
            serialWrite(handle, fct, sizeof(fct));
            csmMTX->csm.ownTokens--;
        }
        ReleaseMutex(csmMTX->mutex);
    }
}

int main() {
    CSM_MTX_t csmMTX;
    initStateMachine(&csmMTX.csm);
    csmMTX.mutex = CreateMutex(NULL, FALSE, NULL);
    if (csmMTX.mutex == NULL) {
        printf("Could not create mutex, got error: %lu\r\n", GetLastError());
        return 1;
    }
    
    const char *port = "\\\\.\\COM7";
    uint32_t baudRate = 115200;
    
    handle = serialOpen(port, baudRate);
    if (!handle) {
        printf("Could not open port\n");
        return 1;
    }
    
    CommStateMachine_t csm;
    initStateMachine(&csm);
    
    HANDLE hRxThread, hTxThread;
    hRxThread = CreateThread(NULL, 0, rxThread, &csmMTX, 0, NULL);    
    hTxThread = CreateThread(NULL, 0, txThread, &csmMTX, 0, NULL);

    WaitForSingleObject(hRxThread, INFINITE);
    WaitForSingleObject(hTxThread, INFINITE);

    CloseHandle(hRxThread);
    CloseHandle(hTxThread);
    CloseHandle(csmMTX.mutex);

    return 0;
}