# TCP 사칙연산 예제 (C)

클라이언트가 `12+347` 같은 문자열을 보내면 서버가 결과를 출력합니다.
두 숫자 사이의 `+`, `-`, `*`, `/`를 지원하며, 음수·소수·공백도 사용할 수 있습니다.
나눗셈은 실수 연산입니다. 괄호나 여러 연산자가 포함된 식은 지원하지 않습니다.

저장소 루트에서 컴파일합니다(macOS/Linux).

```sh
cc -std=c11 -Wall -Wextra -Wpedantic ex/02ex/server.c -o /tmp/tcp_calc_server
cc -std=c11 -Wall -Wextra -Wpedantic ex/02ex/client.c -o /tmp/tcp_calc_client
```

터미널 1에서 서버를 실행합니다. 종료는 `Ctrl+C`입니다.

```sh
/tmp/tcp_calc_server
```

터미널 2에서 식을 전송합니다. `*` 등의 셸 해석을 막기 위해 식에 따옴표를 붙입니다.

```sh
/tmp/tcp_calc_client '12+347'
/tmp/tcp_calc_client '100-23'
/tmp/tcp_calc_client '12*3'
/tmp/tcp_calc_client '7/2'
/tmp/tcp_calc_client '10/0'
```

서버 출력:

```text
TCP calculator listening on port 25001
12 + 347 = 359
100 - 23 = 77
12 * 3 = 36
7 / 2 = 3.5
Error: division by zero
```

다른 컴퓨터의 서버에 접속하려면 IPv4 주소를 추가합니다.

```sh
/tmp/tcp_calc_client '12+347' 192.168.203.161
```

흐름: 클라이언트 `connect → send → close` → 서버 `accept → recv → 계산 → 출력`.
TCP는 메시지 경계를 보존하지 않습니다. 이 예제는 연결 하나에 식 하나를 보내고,
서버가 EOF(`recv`가 0 반환)까지 수신하여 완성된 식을 계산합니다.
결과는 서버 터미널에만 출력하며, 서버는 클라이언트를 한 번에 하나씩 처리합니다.
