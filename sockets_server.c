#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCK_PATH "/tmp/mysock"

int main() {
    unlink(SOCK_PATH); // Удаляем старый файл, если есть

    int s = socket(AF_UNIX, SOCK_STREAM, 0);
    if (s == -1) { perror("socket"); exit(1); }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCK_PATH, sizeof(addr.sun_path) - 1);

    if (bind(s, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("bind"); exit(1);
    }

    if (listen(s, 5) == -1) {
        perror("listen"); exit(1);
    }

    printf("Server listening on %s\n", SOCK_PATH);

    int conn = accept(s, NULL, NULL);
    if (conn == -1) { perror("accept"); exit(1); }

    char buf[100];
    ssize_t n = recv(conn, buf, sizeof(buf) - 1, 0);
    if (n > 0) {
        buf[n] = '\0'; // ВАЖНО: добавляем терминатор
        printf("Received: %s\n", buf);
    }

    close(conn);
    close(s);
    unlink(SOCK_PATH); // Удаляем файл
    return 0;
}

/* Компиляция и запуск
gcc -o server server.c
gcc -o client client.c

./server &   # запускаем сервер в фоне
./client     # клиент отправляет сообщение
*/