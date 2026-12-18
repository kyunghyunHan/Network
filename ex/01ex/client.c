#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#define    SERVER_IP    "192.168.203.161"
// #define PORT        25000
// #define SERVER_IP "127.0.0.1"
#define PORT 25000
#define BUF_SIZE 512

int main(void)
{
    int fd;
    struct sockaddr_in addr = {0};
    char msg[BUF_SIZE];
    ssize_t len;

    fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd < 0) {
        perror("socket");
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);

    inet_pton(AF_INET, SERVER_IP, &addr.sin_addr);

    if (connect(fd, (struct sockaddr *)&addr,
                sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    printf("Server connected\n");

    while (1) {
        printf("Input: ");

        if (fgets(msg, sizeof(msg), stdin) == NULL)
            break;

        if (!strcmp(msg, "q\n"))
            break;

        if (send(fd, msg, strlen(msg), 0) < 0)
            break;

        len = recv(fd, msg, BUF_SIZE - 1, 0);

        if (len <= 0)
            break;

        msg[len] = '\0';
        printf("Recv: %s", msg);
    }

    close(fd);

    return 0;
}