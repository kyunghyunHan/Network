#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 25000
#define BUF_SIZE 512

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in addr = {0};
    char msg[BUF_SIZE];
    ssize_t len;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET,
               SO_REUSEADDR, &opt, sizeof(opt));

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&addr,
             sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        return 1;
    }

    printf("Waiting for client...\n");

    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) {
        perror("accept");
        return 1;
    }

    printf("Client connected\n");

    while (1) {
        len = recv(client_fd, msg, BUF_SIZE - 1, 0);

        if (len <= 0)
            break;

        msg[len] = '\0';
        printf("Recv: %s", msg);

        printf("Input: ");
        if (fgets(msg, sizeof(msg), stdin) == NULL)
            break;

        if (!strcmp(msg, "q\n"))
            break;

        if (send(client_fd, msg, strlen(msg), 0) < 0)
            break;
    }

    close(client_fd);
    close(server_fd);

    return 0;
}