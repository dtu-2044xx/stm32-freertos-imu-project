// #include "/opt/homebrew/include/zmq.h"
#include <zmq.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <assert.h>
#include <math.h>


void *socket;

void setupConnection() {
    //  Socket to talk to clients
    void *context = zmq_ctx_new ();
    socket = zmq_socket (context, ZMQ_PAIR);
    int response = zmq_bind (socket, "tcp://localhost:5555");
    assert (response == 0); // Check if the response code indicates success
}

void sendQuaternion(float q[]) {
    static const char kHeaderQuaternion[] = "quaternion";
    zmq_send(socket, kHeaderQuaternion, sizeof(kHeaderQuaternion)-1, ZMQ_SNDMORE);
    zmq_send(socket, q, sizeof(float)*4, 0);
}


void nonBlockReceiveMessage() {
    char header[32];
    int rc = zmq_recv(socket, header, sizeof(header), ZMQ_DONTWAIT);
    if (rc == -1) return;

    if(strcmp(header, "command") == 0) {
        char msg[256];
        int len = zmq_recv(socket, msg, sizeof(msg), 0);
        msg[len] = '\0';
        printf("Received command: %s\n", msg);
    } else if (strcmp(header, "quaternion") == 0) {
        printf("some other type of message received\n");
    }
}

int t = 0;
void simulateQuaternion(float quat[4]) {
    float angle = t * 0.01;
    quat[0] = cosf(angle/2);
    quat[1] = 0;
    quat[2] = sinf(angle/2);
    quat[3] = 0;

    t++;
}

int main (void)
{
    setupConnection();
    while (1) {
        // sleep (1);
        usleep(300*1000);
        
        //listen for message
        nonBlockReceiveMessage();
        
        // send quaternion
        float quat[4];
        simulateQuaternion(quat);
        sendQuaternion(quat);
        printf("send a quaternion\n");

    }
    return 0;
}