#include "zhelpers.h"

int main(void) {
    void *context = zmq_ctx_new();
    void *subscriber = zmq_socket(context, ZMQ_SUB);
    zmq_connect(subscriber, "tcp://localhost:5556");
    zmq_setsockopt(subscriber, ZMQ_SUBSCRIBE, "Weather", 7);

    printf("Subscriber connected to tcp://localhost:5556\n");

    while (1) {
        char *topic = s_recv(subscriber);
        char *data = s_recv(subscriber);
        printf("%s: %s\n", topic, data);
        free(topic);
        free(data);
    }

    zmq_close(subscriber);
    zmq_ctx_destroy(context);
    return 0;
}
