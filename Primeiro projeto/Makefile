CC=gcc
CFLAGS=-Wall -O2
LIBS=-lcurl -lcjson -lzmq -lncurses

all: req_client rep_server pub_server sub_client broker client server fancy_dashboard

req_client: req_client.c zhelpers.h
	$(CC) $(CFLAGS) -o req_client req_client.c $(LIBS)

rep_server: rep_server.c zhelpers.h
	$(CC) $(CFLAGS) -o rep_server rep_server.c $(LIBS)

pub_server: pub_server.c zhelpers.h
	$(CC) $(CFLAGS) -o pub_server pub_server.c $(LIBS)

sub_client: sub_client.c zhelpers.h
	$(CC) $(CFLAGS) -o sub_client sub_client.c $(LIBS)

broker: broker.c zhelpers.h
	$(CC) $(CFLAGS) -o broker broker.c $(LIBS)

client: client.c zhelpers.h
	$(CC) $(CFLAGS) -o client client.c $(LIBS)

server: server.c zhelpers.h
	$(CC) $(CFLAGS) -o server server.c $(LIBS)

fancy_dashboard: fancy_dashboard.c zhelpers.h
	$(CC) $(CFLAGS) -o fancy_dashboard fancy_dashboard.c $(LIBS)

clean:
	rm -f req_client rep_server pub_server sub_client
