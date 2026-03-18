#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

struct pdu { char type; char data[100]; };

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: %s serverIP port\n", argv[0]); exit(1); }
    int sd, port = atoi(argv[2]);
    struct sockaddr_in sin;
    sd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET; sin.sin_addr.s_addr = inet_addr(argv[1]); sin.sin_port = htons(port);
    connect(sd, (struct sockaddr *)&sin, sizeof(sin));

    while (1) {
        char fname[100];
        printf("Enter filename (or 'quit'): ");
        if (scanf("%s", fname) != 1 || strcmp(fname, "quit") == 0) break;

        struct pdu spdu;
        spdu.type = 'C';
        strcpy(spdu.data, fname);
        write(sd, &spdu, 1 + strlen(spdu.data) + 1);

        FILE *fp = NULL;
        char local[100];
        strcpy(local, fname);
        int rlen;
        while ((rlen = read(sd, &spdu, sizeof(spdu))) > 0) {
            if (spdu.type == 'E') {
                printf("Error: %.*s\n", rlen-1, spdu.data);
                break;
            } else if (spdu.type == 'D' || spdu.type == 'F') {
                if (!fp) fp = fopen(local, "wb");
                fwrite(spdu.data, 1, rlen-1, fp);
                if (spdu.type == 'F') {
                    fclose(fp);
                    printf("Downloaded successfully: %s\n", local);
                    break;
                }
            }
        }
    }
    close(sd);
    return 0;
}
