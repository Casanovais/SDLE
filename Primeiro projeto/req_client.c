#include "zhelpers.h"

int main(void) {
    void *context = zmq_ctx_new();
    void *requester = zmq_socket(context, ZMQ_REQ);
    zmq_connect(requester, "tcp://localhost:5555");

    printf("REQ Client connected to tcp://localhost:5555\n");

    for (int i = 0; i < 10; i++) {
        s_send(requester, "Hello");
        char *reply = s_recv(requester);
        printf("Received reply %d: %s\n", i, reply);
        free(reply);
    }

    zmq_close(requester);
    zmq_ctx_destroy(context);
    return 0;
}
