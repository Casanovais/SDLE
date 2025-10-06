#include <zmq.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>

struct string {
    char *ptr;
    size_t len;
};

void init_string(struct string *s) {
    s->len = 0;
    s->ptr = malloc(1);
    s->ptr[0] = '\0';
}

size_t writefunc(void *ptr, size_t size, size_t nmemb, struct string *s) {
    size_t new_len = s->len + size*nmemb;
    s->ptr = realloc(s->ptr, new_len+1);
    memcpy(s->ptr+s->len, ptr, size*nmemb);
    s->ptr[new_len] = '\0';
    s->len = new_len;
    return size*nmemb;
}

char* fetch_data(const char *url) {
    CURL *curl = curl_easy_init();
    struct string s;
    init_string(&s);

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writefunc);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &s);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return s.ptr;
}

char* get_crypto_price(const char* coin) {
    char url[256];
    snprintf(url, sizeof(url), "https://api.coingecko.com/api/v3/simple/price?ids=%s&vs_currencies=usd", coin);
    char *data = fetch_data(url);

    cJSON *json = cJSON_Parse(data);
    cJSON *usd = cJSON_GetObjectItem(cJSON_GetObjectItem(json, coin), "usd");
    char *result = malloc(64);
    snprintf(result, 64, "%s price: %.2f USD", coin, usd->valuedouble);

    free(data);
    cJSON_Delete(json);
    return result;
}

int main() {
    void *context = zmq_ctx_new();
    void *responder = zmq_socket(context, ZMQ_REP);
    zmq_bind(responder, "tcp://*:5555");

    char buffer[256];
    while(1) {
        zmq_recv(responder, buffer, 255, 0);
        buffer[255] = 0;
        char *reply;

        if (strcmp(buffer, "GET_PRICE BTC") == 0) {
            reply = get_crypto_price("bitcoin");
        } else if (strcmp(buffer, "GET_PRICE ETH") == 0) {
            reply = get_crypto_price("ethereum");
        } else {
            reply = strdup("Unknown command");
        }

        zmq_send(responder, reply, strlen(reply), 0);
        free(reply);
    }

    zmq_close(responder);
    zmq_ctx_destroy(context);
    return 0;
}
