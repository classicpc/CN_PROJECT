CC = gcc
CFLAGS = -Wall -o

TARGETS = echo_server echo_client hello_server hello_client tcp_file_server tcp_file_client time_server time_client udp_file_server udp_file_client

all: $(TARGETS)

echo_server: echo_server.c
	$(CC) echo_server.c $(CFLAGS) echo_server

echo_client: echo_client.c
	$(CC) echo_client.c $(CFLAGS) echo_client

hello_server: hello_server.c
	$(CC) hello_server.c $(CFLAGS) hello_server

hello_client: hello_client.c
	$(CC) hello_client.c $(CFLAGS) hello_client

tcp_file_server: tcp_file_server.c
	$(CC) tcp_file_server.c $(CFLAGS) tcp_file_server

tcp_file_client: tcp_file_client.c
	$(CC) tcp_file_client.c $(CFLAGS) tcp_file_client

time_server: time_server.c
	$(CC) time_server.c $(CFLAGS) time_server

time_client: time_client.c
	$(CC) time_client.c $(CFLAGS) time_client

udp_file_server: udp_file_server.c
	$(CC) udp_file_server.c $(CFLAGS) udp_file_server

udp_file_client: udp_file_client.c
	$(CC) udp_file_client.c $(CFLAGS) udp_file_client

clean:
	rm -f $(TARGETS)

.PHONY: all clean
