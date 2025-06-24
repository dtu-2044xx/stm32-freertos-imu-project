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
    for (;;) {
        int bytesRead = serialRead(handle, bytes, 256, 1);
        if (bytesRead > 0) {
            WaitForSingleObject(csmMTX->mutex, INFINITE);
            for (int i = 0; i < sizeof(bytes); i++) {
                //printf("%c",bytes[i]);
                //printf("0X%X",bytes[i]);
                if (updateStateMachine(&csmMTX->csm, bytes[i]) == 1) {
                    printf("Got package\r\n");
                    unpackQuaternion(csmMTX->csm.rxBuf, &q, 0);
                    csmMTX->csm.ownTokens = 32 - csmMTX->csm.ownTokens;
                    float q2[] = {convert2012ToFloat(q.q1), convert2012ToFloat(q.q2), convert2012ToFloat(q.q3), convert2012ToFloat(q.q0)};
                    sendQuaternion(q2);
                }
                if (csmMTX->csm.bytesRead % 8 == 0) {
                    csmMTX->csm.ownTokens++;
                }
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
        serialWrite(handle, fct, sizeof(fct));
        serialWrite(handle, fct, sizeof(fct));
        serialWrite(handle, fct, sizeof(fct));
        WaitForSingleObject(csmMTX->mutex, INFINITE);
        // If we are connected AND we have tokens to send
        if (csmMTX->csm.state != LISTENING && csmMTX->csm.ownTokens > 0) {
            serialWrite(handle, fct, sizeof(fct));
            printf("Sent FCT\r\n");
            csmMTX->csm.ownTokens--;
        }
        ReleaseMutex(csmMTX->mutex);
        sleepFor(10);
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
    
    CommStateMachine_t csm;
    initStateMachine(&csm);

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