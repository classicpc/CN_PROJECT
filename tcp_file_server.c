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
    while (1) {
        socklen_t clen = sizeof(client);
        new_sd = accept(sd, (struct sockaddr *)&client, &clen);
        char fname[101];
        int n = read(new_sd, fname, 100);
        if (n > 0) fname[n] = '\0';
        FILE *fp = fopen(fname, "rb");
        char buf[101];
        if (!fp) {
            buf[0] = 'E';
            strcpy(buf+1, "Error: file not found or cannot be opened");
            write(new_sd, buf, 1 + strlen(buf+1));
        } else {
            while ((n = fread(buf+1, 1, 99, fp)) > 0) {
                buf[0] = 'D';
                write(new_sd, buf, n+1);
            }
            fclose(fp);
        }
        close(new_sd);
    }
}
