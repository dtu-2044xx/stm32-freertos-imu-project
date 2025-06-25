#include "serial.h"
#include <stdio.h>
#include "communication.h"
#include "timer.h"
#include "windows.h"
#include <zmq.h>
#include "fixedPoint.h"

typedef struct {
  CommStateMachine_t csm;
  HANDLE mutex;
} CSM_MTX_t;

SerialHandle_t handle;

void *zmqsocket;

void setupConnection() {
    //  Socket to talk to clients
    void *context = zmq_ctx_new ();
    zmqsocket = zmq_socket (context, ZMQ_PAIR);
    int response = zmq_bind (zmqsocket, "tcp://localhost:5555");
}

void sendQuaternion(float q[]) {
    static const char kHeaderQuaternion[] = "quaternion";
    zmq_send(zmqsocket, kHeaderQuaternion, sizeof(kHeaderQuaternion)-1, ZMQ_SNDMORE);
    zmq_send(zmqsocket, q, sizeof(float)*4, 0);
}

void nonBlockReceiveMessage() {
    char header[32];
    int rc = zmq_recv(zmqsocket, header, sizeof(header), ZMQ_DONTWAIT);
    if (rc == -1) return;

    if(strcmp(header, "command") == 0) {
        char msg[256];
        int len = zmq_recv(zmqsocket, msg, sizeof(msg), 0);
        msg[len] = '\0';
        printf("Received command: %s\n", msg);
    } else if (strcmp(header, "quaternion") == 0) {
        printf("some other type of message received\n");
    }
}

DWORD WINAPI rxThread(LPVOID lpParam) {
    CSM_MTX_t* csmMTX = (CSM_MTX_t*) lpParam;
    uint8_t bytes[256];
    float fakeAnimation = 0.0f;
    struct mahonyData q;
    size_t lastSendTime = getTimerMS();
    for (;;) {
        int bytesRead = serialRead(handle, bytes, 256, 1);
        if (bytesRead > 0) {
            WaitForSingleObject(csmMTX->mutex, INFINITE);
            for (int i = 0; i < sizeof(bytes); i++) {
                if (updateStateMachine(&csmMTX->csm, bytes[i]) == 1) {
                    unpackQuaternion(csmMTX->csm.rxBuf, &q, 0);
                    csmMTX->csm.ownTokens = 32 - csmMTX->csm.ownTokens;
                    float q2[] = {convert2012ToFloat(q.x), convert2012ToFloat(q.y), convert2012ToFloat(q.z), convert2012ToFloat(q.w)};
                    if (getTimerMS() - lastSendTime >= 8) {
                        lastSendTime = getTimerMS();
                        sendQuaternion(q2);
                    }
                }
            }
            ReleaseMutex(csmMTX->mutex); 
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
    
    const char *port = "\\\\.\\COM8";
    uint32_t baudRate = 921600;
    
    handle = serialOpen(port, baudRate);
    if (!handle) {
        printf("Could not open port\n");
        return 1;
    }
    // Flush serial buffer
    PurgeComm(handle, PURGE_RXCLEAR | PURGE_TXCLEAR);

    setupConnection();
    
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