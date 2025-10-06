#include "zhelpers.h"
#include <unistd.h>

int main(void) {
    void *context = zmq_ctx_new();
    void *publisher = zmq_socket(context, ZMQ_PUB);
    zmq_bind(publisher, "tcp://*:5556");

    printf("Publisher running at tcp://*:5556\n");

    while (1) {
        s_sendmore(publisher, "Weather");
        s_send(publisher, "Sunny 25C");
        sleep(1);
    }

    zmq_close(publisher);
    zmq_ctx_destroy(context);
    return 0;
}
