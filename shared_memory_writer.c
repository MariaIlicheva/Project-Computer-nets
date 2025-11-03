#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define KEY_PATH "/tmp"
#define SHM_SIZE sizeof(int)

int main() {
    key_t key = ftok(KEY_PATH, 'R'); // генерируем ключ
    if (key == -1) { perror("ftok"); exit(1); }

    // Создаём сегмент
    int shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) { perror("shmget"); exit(1); }

    // Присоединяем
    int *shared = (int*)shmat(shmid, NULL, 0);
    if (shared == (void*)-1) { perror("shmat"); exit(1); }

    // Пишем данные
    *shared = 42;
    printf("Writer: wrote %d\n", *shared);

    // Ждём немного, чтобы reader успел прочитать
    sleep(2);

    // Отсоединяем
    shmdt(shared);

    // Удаляем сегмент
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}