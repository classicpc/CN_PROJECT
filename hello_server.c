#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "usage: %s port\n", argv[0]); exit(1); }
    int sd, new_sd, port = atoi(argv[1]);
    struct sockaddr_in server, client;
    sd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET; server.sin_addr.s_addr = INADDR_ANY; server.sin_port = htons(port);
    bind(sd, (struct sockaddr *)&server, sizeof(server));
    listen(sd, 5);
    socklen_t clen = sizeof(client);
    new_sd = accept(sd, (struct sockaddr *)&client, &clen);
    write(new_sd, "Hello from TCP server!\n", 24);
    close(new_sd);
    close(sd);
    return 0;
}
