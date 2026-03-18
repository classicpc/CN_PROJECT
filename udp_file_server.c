#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

struct pdu { char type; char data[100]; };

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "usage: %s port\n", argv[0]); exit(1); }
    int s, port = atoi(argv[1]);
    struct sockaddr_in sin, fsin;
    socklen_t alen = sizeof(fsin);
    s = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET; sin.sin_addr.s_addr = INADDR_ANY; sin.sin_port = htons(port);
    bind(s, (struct sockaddr *)&sin, sizeof(sin));
    listen(s, 5);

    while (1) {
        struct pdu rpdu;
        int n = recvfrom(s, &rpdu, sizeof(rpdu), 0, (struct sockaddr *)&fsin, &alen);
        if (n < 1 || rpdu.type != 'C') continue;
        char fname[101];
        strcpy(fname, rpdu.data);

        FILE *fp = fopen(fname, "rb");
        if (!fp) {
            struct pdu spdu;
            spdu.type = 'E';
            strcpy(spdu.data, "Error: file not found");
            sendto(s, &spdu, 1 + strlen(spdu.data), 0, (struct sockaddr *)&fsin, alen);
            continue;
        }

        struct stat st;
        stat(fname, &st);
        long size = st.st_size, sent = 0;
        while (sent < size) {
            struct pdu spdu;
            int toread = (size - sent > 100) ? 100 : size - sent;
            int nr = fread(spdu.data, 1, toread, fp);
            spdu.type = (sent + nr == size) ? 'F' : 'D';
            sendto(s, &spdu, 1 + nr, 0, (struct sockaddr *)&fsin, alen);
            sent += nr;
        }
        fclose(fp);
    }
}
