#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <ncurses.h>

struct Memory {
    char *response;
    size_t size;
};

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct Memory *mem = (struct Memory *)userp;

    char *ptr = realloc(mem->response, mem->size + realsize + 1);
    if(ptr == NULL) return 0;

    mem->response = ptr;
    memcpy(&(mem->response[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->response[mem->size] = 0;

    return realsize;
}

char* fetch_url(const char *url) {
    CURL *curl;
    CURLcode res;
    struct Memory chunk = {0};

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return chunk.response;
}

int main() {
    initscr();
    noecho();
    cbreak();
    int row, col;
    getmaxyx(stdscr, row, col);

    WINDOW *win = newwin(row, col, 0, 0);

    while(1) {
        werase(win);

        // Fetch BTC price
        char *btc = fetch_url("https://api.coingecko.com/api/v3/simple/price?ids=bitcoin&vs_currencies=usd");
        // Fetch ETH price
        char *eth = fetch_url("https://api.coingecko.com/api/v3/simple/price?ids=ethereum&vs_currencies=usd");
        // Fetch Weather (London)
        char *weather = fetch_url("https://wttr.in/London?format=1");

        box(win, 0, 0);
        mvwprintw(win, 1, 2, "Crypto Prices:");
        mvwprintw(win, 2, 4, "BTC: %s", btc ? btc : "Error");
        mvwprintw(win, 3, 4, "ETH: %s", eth ? eth : "Error");

        mvwprintw(win, 5, 2, "Weather:");
        mvwprintw(win, 6, 4, "%s", weather ? weather : "Error");

        wrefresh(win);

        free(btc);
        free(eth);
        free(weather);

        napms(10000); // refresh every 10 seconds
    }

    endwin();
    return 0;
}
