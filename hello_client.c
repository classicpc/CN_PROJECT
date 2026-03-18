#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFLEN 256

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: %s serverIP port\n", argv[0]); exit(1); }
    int sd, port = atoi(argv[2]);
    struct sockaddr_in server;
    sd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET; server.sin_addr.s_addr = inet_addr(argv[1]); server.sin_port = htons(port);
    connect(sd, (struct sockaddr *)&server, sizeof(server));

    printf("Receive:\n");
    char rbuf[BUFLEN];
    int n;
    while ((n = read(sd, rbuf, BUFLEN)) > 0) {
        write(1, rbuf, n);
    }
    printf("Connection terminated by server (read returned 0).\n");
    close(sd);
    return 0;
}
