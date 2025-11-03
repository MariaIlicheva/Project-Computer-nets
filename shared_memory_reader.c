#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>

#define KEY_PATH "/tmp"
#define SHM_SIZE sizeof(int)

int main() {
    key_t key = ftok(KEY_PATH, 'R');
    if (key == -1) { perror("ftok"); exit(1); }

    // Получаем существующий сегмент
    int shmid = shmget(key, SHM_SIZE, 0);
    if (shmid == -1) { perror("shmget"); exit(1); }

    int *shared = (int*)shmat(shmid, NULL, 0);
    if (shared == (void*)-1) { perror("shmat"); exit(1); }

    printf("Reader: read %d\n", *shared);

    shmdt(shared);
    // Не удаляем — это делает writer
    return 0;
}
/* запуск
gcc -o writer writer.c
gcc -o reader reader.c

./writer &   # запускаем writer в фоне
./reader     # читаем
*/