#include <arpa/inet.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 25001
#define BUF_SIZE 512

static void calculate(const char *expression)
{
    double left, right, result;
    char op, extra;

    // 마지막 %c로 "12+347abc", "1+2+3" 같은 추가 입력을 검사한다.
    if (sscanf(expression, " %lf %c %lf %c", &left, &op, &right, &extra) != 3 ||
        !isfinite(left) || !isfinite(right)) {
        puts("Error: use a number, an operator, and a number (e.g. 12+347)");
        return;
    }

    switch (op) {
    case '+': result = left + right; break;
    case '-': result = left - right; break;
    case '*': result = left * right; break;
    case '/':
        if (right == 0) {
            puts("Error: division by zero");
            return;
        }
        result = left / right;
        break;
    default:
        puts("Error: supported operators are + - * /");
        return;
    }

    if (!isfinite(result)) {
        puts("Error: result is out of range");
        return;
    }
    printf("%g %c %g = %g\n", left, op, right, result);
}

int main(void)
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0 ||
        listen(server_fd, 5) < 0) {
        perror("bind/listen");
        close(server_fd);
        return 1;
    }

    // 파이프로 실행할 때도 계산 결과를 즉시 출력한다.
    setvbuf(stdout, NULL, _IOLBF, 0);
    printf("TCP calculator listening on port %d\n", PORT);

    for (;;) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) {
            if (errno == EINTR)
                continue;
            perror("accept");
            break;
        }

        char expression[BUF_SIZE];
        size_t used = 0;
        int valid = 1;

        // TCP는 데이터가 나뉘어 도착할 수 있으므로 EOF까지 모은다.
        // 이 예제에서는 연결 하나당 식 하나를 전송한다.
        for (;;) {
            if (used == sizeof(expression) - 1) {
                puts("Error: expression too long (maximum 510 bytes)");
                valid = 0;
                break;
            }
            ssize_t n = recv(client_fd, expression + used,
                             sizeof(expression) - 1 - used, 0);
            if (n == 0)
                break;
            if (n < 0) {
                if (errno == EINTR)
                    continue;
                perror("recv");
                valid = 0;
                break;
            }
            used += (size_t)n;
        }

        expression[used] = '\0';
        if (valid)
            calculate(expression);
        close(client_fd);
    }

    close(server_fd);
    return 1;
}
