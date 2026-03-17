/*
 *     daytimed.c
 *
 *     Copyright (C) 2020 Sample Professor (sample@example.com)
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <time.h>

#define MAX_BUF_SIZE 256
#define BACKLOG 10

int main(int argc, char *argv[])
{
    int sock;
    int conn;
    struct sockaddr_in saddr;
    struct sockaddr_in caddr;
    char buf[MAX_BUF_SIZE + 1];
    int len;
    time_t seconds;
    int nonzero = 1;

    if (argc != 2) {
        fprintf(stderr, "Usage: daytimed port_number\n");
        exit(1);
    }

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket error");
        exit(1);
    }

    bzero(&saddr, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(atoi(argv[1]));
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);

    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &nonzero, sizeof(nonzero));

    if (bind(sock, (struct sockaddr *)&saddr, sizeof(saddr)) < 0) {
        perror("bind error");
        exit(1);
    }

    if (listen(sock, BACKLOG) < 0) {
        perror("listen error");
        exit(1);
    }


    while (1) {
        len = sizeof(caddr);
        if ((conn = accept(sock, (struct sockaddr *)&caddr, (socklen_t *)&len)) < 0) {
            perror("connect error");
            exit(1);
        }

        printf("Connected from %s port %d\n", inet_ntoa(caddr.sin_addr), ntohs(caddr.sin_port));
        
        seconds = time(NULL);
        snprintf(buf, MAX_BUF_SIZE, "%s\r\n", ctime(&seconds));
        write(conn, buf, strlen(buf));
        close(conn);
    }
}
