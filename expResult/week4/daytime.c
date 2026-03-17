/*
 *     daytime.c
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

#define MAX_BUF_SIZE 256

int main(int argc, char *argv[])
{
    int sock;
    struct sockaddr_in saddr;
    char buf[MAX_BUF_SIZE + 1];
    int len;

    if (argc != 3) {
        fprintf(stderr, "Usage: daytime ip_adrress port_number\n");
        exit(1);
    }

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket error");
        exit(1);
    }

    bzero(&saddr, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(atoi(argv[2]));

    if (inet_pton(AF_INET, argv[1], &saddr.sin_addr) <= 0) {
        perror("inet_pton error");
        exit(1);
    }

    if (connect(sock, (struct sockaddr *)&saddr, sizeof(saddr)) < 0) {
        perror("connect error");
        exit(1);
    }

    while ((len = read(sock, buf, MAX_BUF_SIZE)) > 0) {
        if (len < 0) {
            perror("read error");
        }

        buf[len] = '\0';
        printf("%s", buf);
    }

    close(sock);
}

