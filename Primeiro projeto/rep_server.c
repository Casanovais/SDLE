#include "zhelpers.h"
#include <unistd.h>

int main(void) {
    void *context = zmq_ctx_new();
    void *responder = zmq_socket(context, ZMQ_REP);
    zmq_bind(responder, "tcp://*:5555");

    printf("REP Server running at tcp://*:5555\n");

    while (1) {
        char *msg = s_recv(responder);
        printf("Received: %s\n", msg);
        free(msg);
        sleep(1);
        s_send(responder, "World");
    }

    zmq_close(responder);
    zmq_ctx_destroy(context);
    return 0;
}
