#include <arpa/inet.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 25001

int main(int argc, char **argv)
{
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s '12+347' [server IPv4]\n", argv[0]);
        return 1;
    }
    if (strlen(argv[1]) > 510) {
        fputs("Expression must be at most 510 bytes\n", stderr);
        return 1;
    }

    signal(SIGPIPE, SIG_IGN);
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    const char *ip = argc == 3 ? argv[2] : "127.0.0.1";
    if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1) {
        fputs("Invalid IPv4 address\n", stderr);
        close(fd);
        return 1;
    }
    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        close(fd);
        return 1;
    }

    size_t sent = 0, length = strlen(argv[1]);
    while (sent < length) {
        ssize_t n = send(fd, argv[1] + sent, length - sent, 0);
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0) {
            perror("send");
            close(fd);
            return 1;
        }
        sent += (size_t)n;
    }

    // 서버는 EOF를 받으면 식 전송이 끝났다고 판단한다.
    close(fd);
    printf("Sent: %s (see the server terminal for the result)\n", argv[1]);
    return 0;
}
