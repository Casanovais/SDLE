#include "zhelpers.h"
#include <string.h>
#include <time.h>

int main(void) {
    void *ctx = zmq_ctx_new();

    // PUB socket to broadcast updates
    void *pub = zmq_socket(ctx, ZMQ_PUB);
    zmq_bind(pub, "tcp://*:5556");

    // REP socket to answer direct queries
    void *rep = zmq_socket(ctx, ZMQ_REP);
    zmq_bind(rep, "tcp://*:5557");

    srand(time(NULL));
    while (1) {
        int temp = rand() % 35;   // random temperature
        int hum  = rand() % 100;  // random humidity
        char msg[50];
        sprintf(msg, "TEMP %d HUM %d", temp, hum);

        // Broadcast current weather
        s_sendmore(pub, "Weather");
        s_send(pub, msg);

        // Non-blocking poll for direct queries
        zmq_pollitem_t items[] = { {rep, 0, ZMQ_POLLIN, 0} };
        zmq_poll(items, 1, 10); // 10 ms
        if (items[0].revents & ZMQ_POLLIN) {
            char *req = s_recv(rep);
            printf("Query: %s\n", req);
            free(req);
            s_send(rep, msg); // reply with current data
        }

        zmq_sleep(1);
    }

    zmq_close(pub);
    zmq_close(rep);
    zmq_ctx_destroy(ctx);
}
