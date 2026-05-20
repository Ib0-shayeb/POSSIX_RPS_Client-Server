CC = gcc

# show all warnings and include debugging info
CFLAGS = -Wall -Wextra -g

all: server client

server: server.c net_utils.c net_utils.h
	$(CC) $(CFLAGS) server.c net_utils.c -o server

client: client.c net_utils.c net_utils.h
	$(CC) $(CFLAGS) client.c net_utils.c -o client

clean:
	rm -f rpsServer rpsClient