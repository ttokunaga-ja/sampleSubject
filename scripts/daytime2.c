/*
 * daytime2.c
 *
 * Interactive daytime client
 * Usage: daytime2 ip_address port_number
 *
 * Commands:
 *  get   - connect to server, print returned time
 *  quit  - exit
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_BUF_SIZE 256

int main(int argc, char *argv[])
{
    char line[128];
    char buf[MAX_BUF_SIZE + 1];

    if (argc != 3) {
        fprintf(stderr, "Usage: daytime2 ip_address port_number\n");
        return 1;
    }

    printf("This program connects to %s:%s\n", argv[1], argv[2]);

    for (;;) {
        printf("> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            /* EOF or error */
            putchar('\n');
            break;
        }

        /* strip newline */
        line[strcspn(line, "\r\n")] = '\0';

        if (strcasecmp(line, "quit") == 0) {
            break;
        } else if (strcasecmp(line, "get") == 0) {
            int s;
            struct sockaddr_in sa;
            ssize_t len;

            printf("Connecting...\n");

            if ((s = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
                perror("socket error");
                continue;
            }

            memset(&sa, 0, sizeof(sa));
            sa.sin_family = AF_INET;
            sa.sin_port = htons(atoi(argv[2]));
            if (inet_pton(AF_INET, argv[1], &sa.sin_addr) <= 0) {
                perror("inet_pton error");
                close(s);
                continue;
            }

            if (connect(s, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
                perror("connect error");
                close(s);
                continue;
            }

            /* read whatever the server sends and print it */
            while ((len = read(s, buf, MAX_BUF_SIZE)) > 0) {
                buf[len] = '\0';
                printf("%s", buf);
            }
            if (len < 0) {
                perror("read error");
            }

            close(s);
        } else if (line[0] == '\0') {
            /* empty line: ignore */
            continue;
        } else {
            printf("Unknown command: %s\n", line);
            printf("Available commands: get, quit\n");
        }
    }

    return 0;
}
