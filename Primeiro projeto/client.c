#include "zhelpers.h"
#include <pthread.h>

void *subscriber_thread(void *arg) {
    void *ctx = arg;
    void *sub = zmq_socket(ctx, ZMQ_SUB);
    zmq_connect(sub, "tcp://localhost:5556");
    zmq_setsockopt(sub, ZMQ_SUBSCRIBE, "Weather", 7);

    while (1) {
        char *topic = s_recv(sub);
        char *data  = s_recv(sub);
        printf("\033[1;34m[Update]\033[0m %s: %s\n", topic, data);
        free(topic); free(data);
    }
}

int main(void) {
    void *ctx = zmq_ctx_new();

    pthread_t tid;
    pthread_create(&tid, NULL, subscriber_thread, ctx);

    void *req = zmq_socket(ctx, ZMQ_REQ);
    zmq_connect(req, "tcp://localhost:5557");

    while (1) {
        zmq_sleep(5);
        s_send(req, "GET_WEATHER");
        char *reply = s_recv(req);
        printf("\033[1;32m[Reply]\033[0m %s\n", reply);
        free(reply);
    }

    zmq_close(req);
    zmq_ctx_destroy(ctx);
}
