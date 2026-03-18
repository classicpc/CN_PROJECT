#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: %s serverIP port\n", argv[0]); exit(1); }
    int sd, port = atoi(argv[2]);
    struct sockaddr_in server;
    sd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET; server.sin_addr.s_addr = inet_addr(argv[1]); server.sin_port = htons(port);
    connect(sd, (struct sockaddr *)&server, sizeof(server));

    char fname[100];
    printf("Enter filename to download: ");
    scanf("%s", fname);
    write(sd, fname, strlen(fname)+1);

    FILE *fp = NULL;
    char buf[101], local[100];
    strcpy(local, fname);
    int first = 1, n;
    while ((n = read(sd, buf, 100)) > 0) {
        if (first) {
            first = 0;
            if (buf[0] == 'E') {
                printf("Error: %s\n", buf+1);
                break;
            } else if (buf[0] == 'D') {
                fp = fopen(local, "wb");
                fwrite(buf+1, 1, n-1, fp);
            }
        } else if (buf[0] == 'D' && fp) {
            fwrite(buf+1, 1, n-1, fp);
        }
    }
    if (fp) fclose(fp);
    close(sd);
    return 0;
}
