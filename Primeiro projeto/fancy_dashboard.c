#include <zmq.h>
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define REFRESH_INTERVAL 2
#define HISTORY_LEN 20

typedef struct {
    char name[8];
    double last_price;
    double history[HISTORY_LEN];
} Crypto;

// Draw a box
void draw_box(int y, int x, int h, int w, const char *title) {
    mvhline(y, x+1, 0, w-2);
    mvvline(y+1, x, 0, h-2);
    mvvline(y+1, x+w-1, 0, h-2);
    mvhline(y+h-1, x+1, 0, w-2);
    mvaddch(y, x, '+'); mvaddch(y, x+w-1, '+');
    mvaddch(y+h-1, x, '+'); mvaddch(y+h-1, x+w-1, '+');
    mvprintw(y, x + 2, "[%s]", title);
}

// Update price and draw mini graph
void fetch_price(void *requester, Crypto *crypto, int y, int x) {
    char buffer[256];
    char cmd[32];
    snprintf(cmd, sizeof(cmd), "GET_PRICE %s", crypto->name);
    zmq_send(requester, cmd, strlen(cmd), 0);
    zmq_recv(requester, buffer, 255, 0);
    buffer[255] = 0;

    double price = atof(buffer);
    // Shift history
    for(int i=HISTORY_LEN-1;i>0;i--) crypto->history[i]=crypto->history[i-1];
    crypto->history[0] = price;

    // Box and title
    draw_box(y, x, 6, HISTORY_LEN+4, crypto->name);

    // Draw mini graph
    double max = price;
    double min = price;
    for(int i=0;i<HISTORY_LEN;i++) {
        if(crypto->history[i] > max) max = crypto->history[i];
        if(crypto->history[i] < min) min = crypto->history[i];
    }

    for(int i=0;i<HISTORY_LEN;i++) {
        int h = 4;
        int val = (int)((crypto->history[i]-min)/(max-min+0.0001) * h);
        if(val == 0) val = 1;
        if(crypto->history[i] > crypto->last_price && crypto->last_price != 0)
            attron(COLOR_PAIR(2));  // green up
        else if(crypto->history[i] < crypto->last_price)
            attron(COLOR_PAIR(1));  // red down
        mvaddch(y+5-val, x+2+i, '*');
        attroff(COLOR_PAIR(1));
        attroff(COLOR_PAIR(2));
    }

    crypto->last_price = price;
}

// Weather box
void fetch_weather(void *requester, const char *city, int y, int x) {
    char buffer[256];
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "GET_WEATHER %s", city);
    zmq_send(requester, cmd, strlen(cmd), 0);
    zmq_recv(requester, buffer, 255, 0);
    buffer[255] = 0;

    draw_box(y, x, 3, 40, "Weather");
    mvprintw(y+1, x+2, "%s: %s", city, buffer);
    clrtoeol();
}

int main() {
    void *context = zmq_ctx_new();
    void *requester = zmq_socket(context, ZMQ_REQ);
    zmq_connect(requester, "tcp://localhost:5555");

    Crypto btc = {"BTC",0,{0}};
    Crypto eth = {"ETH",0,{0}};
    char city[50] = "London";

    initscr(); cbreak(); noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_CYAN, COLOR_BLACK);

    int ch;
    while(1) {
        clear();
        attron(COLOR_PAIR(3));
        mvprintw(0, 2, "=== Fancy Crypto & Weather Dashboard ===");
        attroff(COLOR_PAIR(3));
        mvprintw(20, 2, "Press 'q' to quit, 'c' to change city");

        fetch_price(requester, &btc, 2, 2);
        fetch_price(requester, &eth, 2, 30);
        fetch_weather(requester, city, 10, 2);

        refresh();
        ch = getch();
        if(ch == 'q') break;
        else if(ch == 'c') {
            nodelay(stdscr,FALSE);
            echo();
            mvprintw(22,2,"Enter new city: ");
            scanw("%49s",city);
            noecho();
            nodelay(stdscr,TRUE);
        }

        sleep(REFRESH_INTERVAL);
    }

    endwin();
    zmq_close(requester);
    zmq_ctx_destroy(context);
    return 0;
}
